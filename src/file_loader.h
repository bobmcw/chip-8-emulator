#ifndef FILE_LOADER_H
#define FILE_LOADER_H

/**
 *@brief load instructions into memory starting at 0x200 (default PC value)
 *
 * if the file couldn't be opened the program exits with an error
 *
 *@param fname name of the file with instructions to load
 */
void load_instructions_into_ram(const char *fname);

#endif //FILE_LOADER_H
