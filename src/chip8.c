#include "chip8.h"

#include <stdlib.h>

#include "file_loader.h"
#include "font.h"
#include "sound.h"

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
