#ifndef INSTRUCTION_H
#define INSTRUCTION_H
#include <stdint.h>

#include "chip8.h"

//chip8 instruction indicated by first nibble (4 bits)
#define CLR_SCR 0x00E0
#define RETURN 0x00EE
#define JMP 0x1
#define SET_REG 0x6
#define ADD_REG 0x7
#define SET_IR 0xA
#define DRW 0xD
#define SKIP_EQ 0x3
#define SKIP_NEQ 0x4
#define SKIP_CMP_EQ 0x5
#define SKIP_CMP_NEQ 0x9
#define JMP_OFF 0xB
#define RAND 0xC
#define CALL 0x2

#define SKIP_IF_KEY 0xE
//check to skip if key is held down or is not held down (last 2 nibbles)
#define KEY_DOWN 0x9E
#define KEY_NDOWN 0xA1

#define ARITH_LOGIC 0x8
//arithmetic and logic operations (last nibble)
#define SET 0x0
#define BOR 0x1
#define BAND 0x2
#define XOR 0x3
#define ADD 0x4
#define SUB 0x5
#define REVERSE_SUB 0x7
#define L_SHIFT 0xE
#define R_SHIFT 0x6

#define OTHER 0xF
//timer operation (last 2 nibbles)
#define TIMER_GET 0x07
#define TIMER_SET 0x15
#define SOUND_TIMER_SET 0x18

//other operations (last 2 nibbles)
#define ADD_IR 0x1E
#define BINARY_DECIMAL_CONVERSION 0x33
#define MEM_STORE 0x55
#define MEM_LOAD 0x65
#define GET_KEY 0x0A
#define FONT_CHAR 0x29

typedef uint16_t instruction;

/**@brief fetch the current instruction and increment PC by 2
 *
 * @return current instruction
 */
instruction fetch_instruction(chip8_t* cpu);

/** @brief execute chip-8 instruction
 *  prints an error message on stderr on unknown instruction
 *
 * @param i instruction to be executed
 */
void execute_instruction(chip8_t* cpu, instruction i);
#endif //INSTRUCTION_H
