#ifndef CHIP8_H
#define CHIP8_H

#include<stdint.h>
#include<stdbool.h>
#include <SDL3/SDL_rect.h>

#define RAM_SIZE 4096
#define SCREEN_WIDTH 64
#define SCREEN_HEIGHT 32
#define STACK_SIZE 16
#define NUM_REGS 16
#define KEYPAD_SIZE 16
#define FONT_SIZE 16

typedef struct {
    SDL_FRect rect;
    bool drawn;
} pixel;

typedef struct {
    unsigned char ram[RAM_SIZE];
    uint16_t PC;
    pixel screen[SCREEN_WIDTH][SCREEN_HEIGHT];
    uint8_t regs[NUM_REGS];
    uint16_t IR;
    uint16_t stack[STACK_SIZE];
    uint16_t* SP;
    uint8_t delay_clock;
    uint8_t sound_clock;
    bool keypad[KEYPAD_SIZE];
    const unsigned char KEY_VALUES[KEYPAD_SIZE];
    unsigned char font[FONT_SIZE];
} chip8_t;

void chip8_init(chip8_t* cpu, char* instructions_file);

void chip8_tick(chip8_t* cpu);
#endif //CHIP8_H
