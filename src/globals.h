#ifndef CORE_H
#define CORE_H

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

extern unsigned char ram[4096];

extern uint16_t PC;

extern bool screen[64][32];

extern uint8_t regs[16];

extern uint16_t IR;

extern uint16_t stack[100];

extern uint16_t *SP;

extern uint8_t delay_clock;

extern uint8_t sound_clock;

extern bool keypad[16];

extern const unsigned char KEY_VALUES[16];

extern unsigned char font[16];

#endif //CORE_H
