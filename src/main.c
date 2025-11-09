#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <limits.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_render.h>
#include <stdlib.h>

#include "instruction.h"
#include "keypad.h"
#include "chip8.h"
#include "display.h"

static chip8_t cpu;

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
    if (argc != 2) {
        printf("usage: chip8 program.ch8");
        exit(EXIT_FAILURE);
    }
    if (initialize_screen(&cpu) != SDL_APP_CONTINUE) {
        return SDL_APP_FAILURE;
    }
    chip8_init(&cpu, argv[1]);

    return SDL_APP_CONTINUE;
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS; /* end the program, reporting success to the OS. */
    }
    if (event->type == SDL_EVENT_KEY_UP || event->type == SDL_EVENT_KEY_DOWN) {
        handle_key_event(&cpu, event);
    }
    return SDL_APP_CONTINUE;
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate) {
    chip8_tick(&cpu);
    draw_pixels(&cpu);
    return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result) {
}
