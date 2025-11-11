#include "chip8.h"

#include <stdlib.h>

#include "display.h"
#include "file_loader.h"
#include "font.h"
#include "instruction.h"
#include "sound.h"
#include "timer.h"

void chip8_init(chip8_t* cpu, char* instructions_file) {
    srand(time(NULL));
    cpu->SP = cpu->stack;
    cpu->PC = 0x200;
    load_instructions_into_ram(cpu, instructions_file);
    load_font(cpu);
    if (initialize_audio() != SDL_APP_CONTINUE) {
        perror("failed to initialize audio");
        exit(1);
    }
}
void chip8_tick(chip8_t* cpu) {
    static int num_cycles = 0;
    if (num_cycles++ == 8) {
        update_timers(cpu);
        draw_pixels(cpu);
        num_cycles = 0;
    }
    if (sound_timer_get(cpu) > 0) play_sound();
    execute_instruction(cpu, fetch_instruction(cpu));
}
