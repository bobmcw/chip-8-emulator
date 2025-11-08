#include "keypad.h"

#include <assert.h>

#include "chip8.h"


void handle_key_down(chip8_t* cpu, const SDL_Event *event) {
    SDL_Scancode sc = event->key.scancode;
    switch (sc) {
        case SDL_SCANCODE_1:
            cpu->keypad[KEY_1] = true;
            break;
        case SDL_SCANCODE_2:
            cpu->keypad[KEY_2] = true;
            break;
        case SDL_SCANCODE_3:
            cpu->keypad[KEY_3] = true;
            break;
        case SDL_SCANCODE_4:
            cpu->keypad[KEY_C] = true;
            break;
        case SDL_SCANCODE_Q:
            cpu->keypad[KEY_4] = true;
            break;
        case SDL_SCANCODE_W:
            cpu->keypad[KEY_5] = true;
            break;
        case SDL_SCANCODE_E:
            cpu->keypad[KEY_6] = true;
            break;
        case SDL_SCANCODE_R:
            cpu->keypad[KEY_D] = true;
            break;
        case SDL_SCANCODE_A:
            cpu->keypad[KEY_7] = true;
            break;
        case SDL_SCANCODE_S:
            cpu->keypad[KEY_8] = true;
            break;
        case SDL_SCANCODE_D:
            cpu->keypad[KEY_9] = true;
            break;
        case SDL_SCANCODE_F:
            cpu->keypad[KEY_E] = true;
            break;
        case SDL_SCANCODE_Z:
            cpu->keypad[KEY_A] = true;
            break;
        case SDL_SCANCODE_X:
            cpu->keypad[KEY_0] = true;
            break;
        case SDL_SCANCODE_C:
            cpu->keypad[KEY_B] = true;
            break;
        case SDL_SCANCODE_V:
            cpu->keypad[KEY_F] = true;
            break;
        default:
            break;
    }
}

void handle_key_up(chip8_t* cpu, const SDL_Event *event) {
    SDL_Scancode sc = event->key.scancode;
    switch (sc) {
        case SDL_SCANCODE_1:
            cpu->keypad[KEY_1] = false;
            break;
        case SDL_SCANCODE_2:
            cpu->keypad[KEY_2] = false;
            break;
        case SDL_SCANCODE_3:
            cpu->keypad[KEY_3] = false;
            break;
        case SDL_SCANCODE_4:
            cpu->keypad[KEY_C] = false;
            break;
        case SDL_SCANCODE_Q:
            cpu->keypad[KEY_4] = false;
            break;
        case SDL_SCANCODE_W:
            cpu->keypad[KEY_5] = false;
            break;
        case SDL_SCANCODE_E:
            cpu->keypad[KEY_6] = false;
            break;
        case SDL_SCANCODE_R:
            cpu->keypad[KEY_D] = false;
            break;
        case SDL_SCANCODE_A:
            cpu->keypad[KEY_7] = false;
            break;
        case SDL_SCANCODE_S:
            cpu->keypad[KEY_8] = false;
            break;
        case SDL_SCANCODE_D:
            cpu->keypad[KEY_9] = false;
            break;
        case SDL_SCANCODE_F:
            cpu->keypad[KEY_E] = false;
            break;
        case SDL_SCANCODE_Z:
            cpu->keypad[KEY_A] = false;
            break;
        case SDL_SCANCODE_X:
            cpu->keypad[KEY_0] = false;
            break;
        case SDL_SCANCODE_C:
            cpu->keypad[KEY_B] = false;
            break;
        case SDL_SCANCODE_V:
            cpu->keypad[KEY_F] = false;
            break;
        default:
            break;
    }
}
int key_to_index(int key) {
    switch (key) {
        case 0:
            return KEY_0;
        case 1:
            return KEY_1;
        case 2:
            return KEY_2;
        case 3:
            return KEY_3;
        case 4:
            return KEY_4;
        case 5:
            return KEY_5;
        case 6:
            return KEY_6;
        case 7:
            return KEY_7;
        case 8:
            return KEY_8;
        case 9:
            return KEY_9;
        case 0xA:
            return KEY_A;
        case 0xB:
            return KEY_B;
        case 0xC:
            return KEY_C;
        case 0xD:
            return KEY_D;
        case 0xE:
            return KEY_E;
        case 0xF:
            return KEY_F;
        default:
            return -1;
    }
}

void handle_key_event(chip8_t* cpu, const SDL_Event *event) {
    assert(event->type == SDL_EVENT_KEY_UP || event->type == SDL_EVENT_KEY_DOWN);
    if (event->type == SDL_EVENT_KEY_UP) {
        handle_key_up(cpu, event);
    } else if (event->type == SDL_EVENT_KEY_DOWN) {
        handle_key_down(cpu, event);
    }
}
