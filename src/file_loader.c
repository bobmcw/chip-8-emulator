#include "file_loader.h"
#include <stdio.h>
#include <stdlib.h>

#include "chip8.h"
#include "debug.h"

void load_instructions_into_ram(chip8_t* cpu ,const char* fname) {
  FILE *f = fopen(fname, "rb");
  if (!f) {
    perror("file could not be opened\n");
    exit(EXIT_FAILURE);
  }
  unsigned char byte;
  fseek(f,0, SEEK_END);
  long filelen = ftell(f);
  rewind(f);
  unsigned char *current_addr = cpu->ram + cpu->PC;
  for (int i = 0; i < filelen; i++) {
    fread(&byte, 1,1, f);
    DEBUG_PRINTF("%x\n", byte);
    *current_addr++ = byte;
  }
  fclose(f);
}
