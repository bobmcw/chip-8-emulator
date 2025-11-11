#ifndef CLOCK_H
#define CLOCK_H
#include "chip8.h"

void run_at_frequency(const unsigned int freq, void (*func)(chip8_t* cpu), chip8_t* cpu);

#endif //CLOCK_H
