#ifndef FILE_LOADER_H
#define FILE_LOADER_H

#include "chip8.h"
/**
 *@brief load instructions into memory starting at 0x200 (default PC value)
 *
 * if the file couldn't be opened the program exits with an error
 *
 *@param cpu pointer to the cpu to load instructions into
 *@param fname name of the file with instructions to load
 */
void load_instructions_into_ram(chip8_t* cpu ,const char *fname);

#endif //FILE_LOADER_H
