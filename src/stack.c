#include "stack.h"
#include <stdint.h>

#include "chip8.h"

void stack_push(chip8_t* cpu, uint16_t addr) {
    *cpu->SP++ = addr;
}

uint16_t stack_pop(chip8_t* cpu) {
    return *cpu->SP--;
}