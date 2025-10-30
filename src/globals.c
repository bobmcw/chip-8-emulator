#include "globals.h"
#include <stddef.h>

unsigned char ram[4096];

uint16_t PC = 0x200;

bool screen[64][32];

uint8_t regs[16];

uint16_t IR = 0x0;

//arbitrary number
uint16_t stack[100];

uint16_t *SP = stack;

uint8_t delay_clock = 0;

uint8_t sound_clock = 0;

bool keypad[16] = {false};

unsigned char font[16];

const unsigned char KEY_VALUES[16] = {
    0x1, 0x2, 0x3, 0xC,
    0x4, 0x5, 0x6, 0xD,
    0x7, 0x8, 0x9, 0xE,
    0xA, 0x0, 0xB, 0xF
};
