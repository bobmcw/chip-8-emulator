#ifndef KEYPAD_H
#define KEYPAD_H

#include <SDL3/SDL_events.h>
#include "chip8.h"
/* keypad
 * 1 2 3 C
 * 4 5 6 D
 * 7 8 9 E
 * A 0 B F
 */
#define KEY_1 0
#define KEY_2 1
#define KEY_3 2
#define KEY_C 3
#define KEY_4 4
#define KEY_5 5
#define KEY_6 6
#define KEY_D 7
#define KEY_7 8
#define KEY_8 9
#define KEY_9 0xA
#define KEY_E 0xB
#define KEY_A 0xC
#define KEY_0 0xD
#define KEY_B 0xE
#define KEY_F 0xF


void handle_key_event(chip8_t* cpu, const SDL_Event *event);

int key_to_index(int key);

#endif //KEYPAD_H
