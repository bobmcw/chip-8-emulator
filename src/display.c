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
    const float pixel_scale = 5.0f;
    const float screen_width = 64.0f * pixel_scale;
    const float screen_height = 32.0f * pixel_scale;

    int w = 0, h = 0;
    SDL_GetRenderOutputSize(renderer, &w, &h);

    int start_x = (int)((w / 2.0f) - (screen_width / 2.0f));
    int start_y = (int)((h / 2.0f) - (screen_height / 2.0f));
    //create the pixels
    for (int i = 0; i < 64; i++) {
        for (int j = 0; j < 32; j++) {
            SDL_FRect rect;
            rect.x = (float) start_x + (float) i * pixel_scale;
            rect.y = (float) start_y + (float) j * pixel_scale;
            rect.w = pixel_scale;
            rect.h = pixel_scale;
            cpu->screen[i][j].rect = rect;
        }
    }
    return SDL_APP_CONTINUE;
}
