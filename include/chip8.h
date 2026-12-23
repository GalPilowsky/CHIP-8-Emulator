#ifndef CHIP8_H
#define CHIP8_H

#include <stdint.h>

#define MEMORY_SIZE 4096
#define ROM_START 0x200
#define FONT_START 0X050
#define DISPLAY_W 64
#define DISPLAY_H 32

typedef struct{
    uint8_t memory[MEMORY_SIZE]; 
    uint8_t V[16]; // V1...V16 registers
    uint16_t I; // Index (address) register
    uint16_t pc; // program counter
    uint16_t stack[16];
    uint16_t sp; // stack pointer
    uint8_t delay_timer;
    uint8_t sound_timer;
    uint8_t display[DISPLAY_W*DISPLAY_H];
    uint8_t keypad[16];
} Chip8;

void chip8_init(Chip8 *cpu);

int chip8_load_rom(Chip8 *cpu, const char *path);
void chip8_cycle(Chip8 *cpu);
void chip8_tick_timer(Chip8 *cpu);

#endif

