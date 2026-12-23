#include "chip8.h"
#include <stddef.h>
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
                default:
                    fprintf(stderr, "Unkown opcode: 0x%04X\n", opcode);
            }
            break;

        case(0x1000):
            // Jump to
            cpu->pc = opcode & 0x0FFF;
            break;

        case(0x6000):
            // Load to register
            cpu->V[x]= opcode & 0x00FF;
            break;

        case(0x7000):
            // Add immediate
            cpu->V[x]+= opcode & 0x00FF;
            break;

        case(0xA000):
            // Load to index register
            cpu->I= opcode & 0x0FFF;
            break;

        case(0xD000):{
            uint8_t start_x = cpu->V[x] % DISPLAY_W;
            uint8_t start_y = cpu->V[y] % DISPLAY_H;
            cpu->V[0xF] = 0;

            for (uint8_t row = 0; row < n; ++row) {
                if (start_y + row >= DISPLAY_H) {
                    break; // clip at bottom edge
                }
            
                uint8_t sprite_byte = cpu->memory[cpu->I + row];
            
                for (uint8_t col = 0; col < 8; ++col) {
                    if (start_x + col >= DISPLAY_W) {
                        break; // clip at right edge
                    }
                
                    if (sprite_byte & (0x80 >> col)) {
                        int idx = (start_y + row) * DISPLAY_W + (start_x + col);
                        if (cpu->display[idx] == 1) {
                            cpu->V[0xF] = 1; // collision: lit pixel erased
                        }
                        cpu->display[idx] ^= 1;
                    }
                }
            }
            break;
        }

        default:
            fprintf(stderr, "Unkown opcode: 0x%04X\n", opcode);
        
    }

}