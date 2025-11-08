#include "chip8.h"

void chip8_init(chip8_t* cpu) {
    cpu->SP = cpu->stack;
    cpu->PC = 0x200;
}