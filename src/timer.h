#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

#include "chip8.h"

/**@brief updates the delay and sound timers
 *        by the amount of ticks since last update at 60 Hz
 * 
 */
void update_timers(chip8_t* cpu);;

/**
 * 
 * @return current value of the delay timer
 */
uint8_t delay_timer_get(chip8_t* cpu);

/**
 * 
 * @param val value to set the delay timer to
 */
void delay_timer_set(chip8_t* cpu, uint8_t val);

/**
 * 
 * @return current value of the sound timer
 */
uint8_t sound_timer_get(chip8_t* cpu);

/**
 * 
 * @param val value to set the sound timer to
 */
void sound_timer_set(chip8_t* cpu, uint8_t val);

#endif //TIMER_H
