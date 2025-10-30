#include "file_loader.h"
#include <stdio.h>
#include <stdlib.h>
#include "globals.h"

void load_instructions_into_ram(const char *fname) {
  FILE *f = fopen(fname, "rb");
  if (!f) {
    printf("file could not be opened");
    exit(EXIT_FAILURE);
  }
  unsigned char byte;
  fseek(f,0, SEEK_END);
  long filelen = ftell(f);
  rewind(f);
  unsigned char *current_addr = ram + PC;
  for (int i = 0; i < filelen; i++) {
    fread(&byte, 1,1, f);
    printf("%x\n", byte);
    *current_addr++ = byte;
  }
}
