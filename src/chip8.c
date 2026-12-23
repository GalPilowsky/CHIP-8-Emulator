#include "chip8.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static const uint8_t FONTSET[80] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

void chip8_init(Chip8 *cpu){
    memset(cpu, 0, sizeof(*cpu));
    cpu->pc = ROM_START;
    memcpy(&(cpu->memory[FONT_START]), FONTSET, sizeof(FONTSET));
}

int chip8_load_rom(Chip8 *cpu, const char *path){
    FILE *fp = NULL;
    long size = 0;
    if((fp = fopen(path, "rb")) == NULL){
        fprintf(stderr, "Error openning file : %s\n", path);
        return 0;
    }
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);

    if((size > MEMORY_SIZE - ROM_START) || size<=0){
        fprintf(stderr, "Error getting file size : %s\n", path);
        fclose(fp);
        return 0;
    }
    rewind(fp);

    size_t n = fread(cpu->memory+ROM_START, 1, (size_t)size, fp);
    if (n != (size_t)size){
        fprintf(stderr, "Error reading file : %s\n", path);
        fclose(fp);
        return 0;
    }else{
        fclose(fp);
        return 1;
    }
}

void chip8_tick_timer(Chip8 *cpu){
    if(cpu->delay_timer > 0) cpu->delay_timer--;
    if(cpu->sound_timer > 0) cpu->sound_timer--;
}

void chip8_cycle(Chip8 *cpu){
    // fetching opcode
    uint16_t opcode = 0x0000;
    opcode = (cpu->memory[cpu->pc] << 8 ) | (cpu->memory[cpu->pc+1]);
    cpu->pc+=2;

    int x = (opcode & 0x0F00)>>8;
    int y = (opcode & 0x00F0)>>4;
    int n = opcode & 0x000F;

    // decoding opcode
    switch (opcode & 0xF000) {
        case(0x0000):
            switch(opcode){
                case(0x00E0):
                    // Clear display
                    memset(cpu->display, 0, sizeof(cpu->display));
                    break;
                case(0x00EE):
                    // Return from subroutine
                    cpu->sp--;
                    cpu->pc = cpu->stack[cpu->sp];
                    break;
                default:
                    fprintf(stderr, "Unkown opcode: 0x%04X\n", opcode);
            }
            break;

        case(0x1000):
            // Jump to
            cpu->pc = opcode & 0x0FFF;
            break;

        case(0x2000):
            // Call subroutine
            cpu->stack[cpu->sp++] = cpu->pc;
            cpu->pc = opcode & 0x0FFF;
            break;

        case(0x3000):
            // Conditional skip
            if(cpu->V[x] == (opcode & 0x00FF)){
                cpu->pc+=2;
            }
            break;

        case(0x4000):
            // Conditional skip
            if(cpu->V[x] != (opcode & 0x00FF)){
                cpu->pc+=2;
            }
            break;

        case(0x5000):
            // Conditional skip
            if(n==0 && (cpu->V[x] == cpu->V[y])){
                cpu->pc+=2;
            }
            break;

            
        case(0x6000):
            // Load to register
            cpu->V[x]= opcode & 0x00FF;
            break;
            
        case(0x7000):
            // Add immediate
            cpu->V[x]+= opcode & 0x00FF;
            break;

        case(0x8000):
            switch(n){
                case(0x0):
                    cpu->V[x] = cpu->V[y];
                    break;

                case(0x1):
                    cpu->V[x] |= cpu->V[y];
                    break;

                case(0x2):
                    cpu->V[x] &= cpu->V[y];
                    break;

                case(0x3):
                    cpu->V[x] ^= cpu->V[y];
                    break;

                case(0x4):{
                    uint16_t sum = (uint16_t)cpu->V[x] + cpu->V[y];
                    uint8_t flag = 0;
                    if(sum>0XFF){
                        // if there is an overflow
                        flag = 1;
                    }
                    cpu->V[x] = sum;
                    cpu->V[0xF] = flag;
                    break;
                }

                case(0x5):{
                    uint8_t diff = (uint16_t)cpu->V[x] - cpu->V[y];
                    uint8_t flag = 0;
                    if(cpu->V[x] >= cpu->V[y]){
                        // if there is no borrow
                        flag = 1;
                    }
                    cpu->V[x] = diff;
                    cpu->V[0xF] = flag;
                    break;
                }

                case(0x6):{
                    uint8_t flag = cpu->V[x] & 1;
                    cpu->V[x] >>=1;
                    cpu->V[0xF] = flag;
                    break;
                }

                case(0x7):{
                    uint8_t diff = (uint16_t)cpu->V[y] - cpu->V[x];
                    uint8_t flag = 0;
                    if(cpu->V[y] >= cpu->V[x]){
                        // if there is no borrow
                        flag = 1;
                    }
                    cpu->V[x] = diff;
                    cpu->V[0xF] = flag;
                    break;
                }

                case(0xE):{
                    uint8_t flag = (cpu->V[x]>>7) & 1;
                    cpu->V[x] <<=1;
                    cpu->V[0xF] = flag;
                    break;
                }
                default:
                    fprintf(stderr, "Unkown opcode: 0x%04X\n", opcode);
            }
            break;

            
        case(0x9000):
            // Conditional skip
            if(n==0 && (cpu->V[x] != cpu->V[y])){
                cpu->pc+=2;
            }
            break;

        case(0xA000):
            // Load to index register
            cpu->I= opcode & 0x0FFF;
            break;

        case(0xB000):
            // Jump with offset
            cpu->pc = (opcode & 0x0FFF) + cpu->V[0];
            break;

        case(0xC000):
            // Random byte
            cpu->V[x]= (0xFF & rand()) &(opcode & 0x00FF);
            break;
            
        case(0xD000):{
            size_t start_x = cpu->V[x] % DISPLAY_W;
            size_t start_y = cpu->V[y] % DISPLAY_H;
            size_t sprite_h = n;
            uint16_t sprite_row_address = cpu->I;
            cpu->V[0xF] = 0;

            for(size_t row = 0; row < sprite_h; ++row){
                if(start_y+row >= DISPLAY_H) break;
                for(size_t col = 0; col < 8; ++col){
                    if(start_x+col >= DISPLAY_W) break;
                    size_t idx = (start_y+row)*DISPLAY_W + start_x + col;
                    int pixel = (cpu->memory[sprite_row_address+row] >> (7-col)) & 1;
                    if(pixel == 1){
                        if(cpu->display[idx] == 1){
                            // collision (already on bit)
                            cpu->V[0xF] = 1;
                        }
                        cpu->display[idx] ^= 1;
                    }
                }
            }
            break;
        }

        case(0xE000):
            switch(opcode & 0x00FF){
                case(0x9E):
                    if(cpu->keypad[cpu->V[x]& 0xF]){
                        cpu->pc+=2;
                    }
                    break;

                case(0xA1):
                    if(!(cpu->keypad[cpu->V[x]& 0xF])){
                        cpu->pc+=2;
                    }
                    break;
                default:
                    fprintf(stderr, "Unkown opcode: 0x%04X\n", opcode);
            }
            break;

        case(0xf000):
            switch(opcode & 0x00FF){
                case(0x07):
                    cpu->V[x] = cpu->delay_timer;
                    break;

                case(0x0A):{
                    int pressed = 0;
                    for (uint16_t k = 0; k < sizeof(cpu->keypad)/ sizeof(uint8_t); ++k){
                        if (cpu->keypad[k]){
                            cpu->V[x] = k;
                            pressed=1;
                            break;
                        }
                    }
                    if(!pressed) cpu->pc-= 2;
                    break;
                }

                case(0x15):
                    cpu->delay_timer = cpu->V[x];
                    break;

                case(0x18):
                    cpu->sound_timer = cpu->V[x];
                    break;

                case(0x1E):
                    cpu->I += cpu->V[x];
                    break;

                case(0x29):
                    // point to a digit sprite
                    cpu->I = FONT_START + (cpu->V[x] & 0xF)*5;
                    break;

                case(0x33):{
                    // splits number and stores digits in memory
                    uint8_t num = cpu->V[x];
                    cpu->memory[cpu->I+2] = num %10;
                    num/= 10;
                    cpu->memory[cpu->I+1] = num % 10;
                    num/= 10;
                    cpu->memory[cpu->I] = num % 10;
                    break;

                }

                case(0x55):{
                    // copy registers to memory
                    for(int i = 0; i <= x; ++i){
                        cpu->memory[cpu->I + i] = cpu->V[i];
                    }
                    break;
                }

                case(0x65):
                    // copy memory to registers
                    for(int i = 0; i <= x; ++i){
                        cpu->V[i] = cpu->memory[cpu->I + i];
                    }
                    break;

                default:
                    fprintf(stderr, "Unkown opcode: 0x%04X\n", opcode);
                    break;
            }
            break;
        
        default:
            fprintf(stderr, "Unkown opcode: 0x%04X\n", opcode);
            break;
    }
}
