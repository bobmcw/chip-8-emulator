#ifndef STACK_H
#define STACK_H

#include <stdint.h>

#include "chip8.h"

/**@brief push an address onto the stack and increment the stack pointer
 *
 * the stack overflowing or underflowing is undefined behavior
 *
 * @param addr address to put on the stack
 */
void stack_push(chip8_t* cpu, uint16_t addr);

/** @brief decrement the stack pointer
 *
 * @return address popped from the stack
 */
uint16_t stack_pop(chip8_t* cpu);


#endif //STACK_H
