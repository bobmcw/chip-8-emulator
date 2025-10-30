#include "stack.h"
#include <stdint.h>

#include "globals.h"

void stack_push(uint16_t addr) {
    *SP++ = addr;
}

uint16_t stack_pop(void) {
    return *SP--;
}