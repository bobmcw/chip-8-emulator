#include "display.h"

#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_render.h>

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

void draw_pixels(chip8_t* cpu) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);


    // draw pixels
    for (int i = 0; i < sizeof(cpu->screen) / sizeof(cpu->screen[0]); i++) {
        for (int j = 0; j < sizeof(cpu->screen[0]) / sizeof(cpu->screen[0][0]); j++) {
            if (cpu->screen[i][j].drawn) {
                SDL_RenderRect(renderer, &cpu->screen[i][j].rect);
            }
        }
    }
    SDL_RenderPresent(renderer);
}

SDL_AppResult initialize_screen(chip8_t* cpu) {

    if (!SDL_CreateWindowAndRenderer("chip8", 800, 600, SDL_WINDOW_FULLSCREEN, &window, &renderer)) {
        SDL_Log("Couldn't create window and renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    int w = 0, h = 0;
    SDL_GetRenderOutputSize(renderer, &w, &h);
    int start_x = w / 2 - 64;
    int start_y = h / 2 - 32;
    //create the pixels
    for (int i = 0; i < sizeof(cpu->screen) / sizeof(cpu->screen[0]); i++) {
        for (int j = 0; j < sizeof(cpu->screen[0]) / sizeof(cpu->screen[0][0]); j++) {
            SDL_FRect rect;
            rect.x = (float) start_x + (float) i * 5.0f;
            rect.y = (float) start_y + (float) j * 5.0f;
            rect.w = 5;
            rect.h = 5;
            cpu->screen[i][j].rect = rect;
        }
    }
    return SDL_APP_CONTINUE;
}
