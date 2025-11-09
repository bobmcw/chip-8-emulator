#ifndef DISPLAY_H
#define DISPLAY_H

#include <SDL3/SDL_init.h>

#include "chip8.h"

void draw_pixels(chip8_t* cpu);

SDL_AppResult initialize_screen(chip8_t* cpu);

#endif //DISPLAY_H
