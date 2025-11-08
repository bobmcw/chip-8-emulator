#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <limits.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_render.h>
#include "file_loader.h"
#include "instruction.h"
#include <stdlib.h>

#include "font.h"
#include "keypad.h"
#include "sound.h"
#include "timer.h"
#include "chip8.h"

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static chip8_t cpu;

static SDL_FRect sdl_pixels[64][32];

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
    srand(time(NULL));
    chip8_init(&cpu);
    if (argc != 2) {
        printf("usage: chip8 program.ch8");
        exit(EXIT_FAILURE);
    }
    load_instructions_into_ram(&cpu, argv[1]);
    load_font(&cpu);
    if (initialize_audio() != SDL_APP_CONTINUE) {
        return SDL_APP_FAILURE;
    }
    /* Create the window */
    if (!SDL_CreateWindowAndRenderer("Hello World", 800, 600, SDL_WINDOW_FULLSCREEN, &window, &renderer)) {
        SDL_Log("Couldn't create window and renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    int w = 0, h = 0;
    SDL_GetRenderOutputSize(renderer, &w, &h);
    int start_x = w / 2 - 64;
    int start_y = h / 2 - 32;
    //create the pixels
    for (int i = 0; i < sizeof(sdl_pixels) / sizeof(sdl_pixels[0]); i++) {
        for (int j = 0; j < sizeof(sdl_pixels[0]) / sizeof(sdl_pixels[0][0]); j++) {
            SDL_FRect rect;
            rect.x = (float) start_x + (float) i * 5.0f;
            rect.y = (float) start_y + (float) j * 5.0f;
            rect.w = 5;
            rect.h = 5;
            sdl_pixels[i][j] = rect;
        }
    }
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
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    update_timers(&cpu);
    if (sound_timer_get(&cpu) > 0) play_sound();
    execute_instruction(&cpu, fetch_instruction(&cpu));

    // draw pixels
    for (int i = 0; i < sizeof(cpu.screen) / sizeof(cpu.screen[0]); i++) {
        for (int j = 0; j < sizeof(cpu.screen[0]) / sizeof(cpu.screen[0][0]); j++) {
            if (cpu.screen[i][j]) {
                SDL_RenderRect(renderer, &sdl_pixels[i][j]);
            }
        }
    }
    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result) {
}
