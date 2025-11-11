#include "instruction.h"

#include <limits.h>
#include <stdlib.h>

#include "debug.h"
#include "keypad.h"
#include "timer.h"
#include "chip8.h"
#include "display.h"

instruction fetch_instruction(chip8_t* cpu) {
    instruction i = *(cpu->ram + cpu->PC);
    i = i << 8;
    i = i | *(cpu->ram + cpu->PC + 1);
    cpu->PC += 2;
    return i;
}

void execute_instruction(chip8_t* cpu, instruction i) {
    static unsigned char pressed_key_index; //for GET_KEY
    DEBUG_PRINTF("executing instruction: %04x ", i);
    unsigned char nibbles[4];
    instruction tmp = i;
    for (int j = 3; j >= 0; j--) {
        nibbles[j] = (unsigned char) (tmp & 0b1111);
        tmp >>= 4;
    }
    switch (nibbles[0]) {
        case 0x0:
            if (i == CLR_SCR) {
                DEBUG_PRINTF("clear screen\n");
                for (int i = 0; i < sizeof(cpu->screen) / sizeof(cpu->screen[0]); i++) {
                    for (int j = 0; j < sizeof(cpu->screen[0]) / sizeof(cpu->screen[0][0]); j++) {
                        cpu->screen[i][j].drawn = false;
                    }
                }
            } else if (i == RETURN) {
                DEBUG_PRINTF("return\n");
                cpu->PC = *--cpu->SP;
            } else {
                fprintf(stderr,"invalid instruction: %04x\n", i);
            }
            break;
        case JMP:
            DEBUG_PRINTF("jump\n");
            cpu->PC = nibbles[1] << 8 | nibbles[2] << 4 | nibbles[3];
            break;
        case SET_REG:
            DEBUG_PRINTF("set register\n");
            cpu->regs[nibbles[1]] = nibbles[2] << 4 | nibbles[3];
            break;
        case ADD_REG:
            DEBUG_PRINTF("add to register\n");
            cpu->regs[nibbles[1]] += nibbles[2] << 4 | nibbles[3];
            break;
        case SET_IR:
            DEBUG_PRINTF("set index register\n");
            cpu->IR = nibbles[1] << 8 | nibbles[2] << 4 | nibbles[3];
            break;
        case DRW: {
            DEBUG_PRINTF("draw sprite\n");
            unsigned char original_x = (cpu->regs[nibbles[1]] % 64);
            unsigned char x = original_x;
            unsigned char y = (cpu->regs[nibbles[2]] % 32);
            unsigned char n = nibbles[3];
            cpu->regs[0xF] = 0;
            for (int j = 0; j < n; j++) {
                //fetch the current byte of the sprite
                unsigned char byte = cpu->ram[cpu->IR + j];
                while (byte != 0) {
                    if (x > 63)
                        break;
                    if (byte & 1 << (CHAR_BIT - 1)) {
                        if (cpu->screen[x][y].drawn) {
                            cpu->regs[0xF] = 1;
                            cpu->screen[x][y].drawn = false;
                        } else {
                            cpu->screen[x][y].drawn = true;
                        }
                    }
                    byte = byte << 1;
                    x++;
                }
                if (y > 31)
                    break;
                y++;
                x = original_x;
            }
            draw_pixels(cpu);
            break;
        }
        case SKIP_EQ:
            DEBUG_PRINTF("skip if equal\n");
            if (cpu->regs[nibbles[1]] == ((nibbles[2] << 4) | nibbles[3])) cpu->PC += 2;
            break;
        case SKIP_NEQ:
            DEBUG_PRINTF("skip if not equal\n");
            if (cpu->regs[nibbles[1]] != ((nibbles[2] << 4) | nibbles[3])) cpu->PC += 2;
            break;
        case SKIP_CMP_EQ:
            DEBUG_PRINTF("skip if register comparison equal\n");
            if (cpu->regs[nibbles[1]] == cpu->regs[nibbles[2]]) cpu->PC += 2;
            break;
        case SKIP_CMP_NEQ:
            DEBUG_PRINTF("skip if register comparison not equal\n");
            if (cpu->regs[nibbles[1]] != cpu->regs[nibbles[2]]) cpu->PC += 2;
            break;
        case ARITH_LOGIC: {
            switch (nibbles[3]) {
                case SET:
                    DEBUG_PRINTF("set value of one register to value of another\n");
                    cpu->regs[nibbles[1]] = cpu->regs[nibbles[2]];
                    break;
                case BOR:
                    DEBUG_PRINTF("binary or\n");
                    cpu->regs[nibbles[1]] = cpu->regs[nibbles[1]] | cpu->regs[nibbles[2]];
                    break;
                case BAND:
                    DEBUG_PRINTF("binary and\n");
                    cpu->regs[nibbles[1]] = cpu->regs[nibbles[1]] & cpu->regs[nibbles[2]];
                    break;
                case XOR:
                    DEBUG_PRINTF("exclusive or\n");
                    cpu->regs[nibbles[1]] = cpu->regs[nibbles[1]] ^ cpu->regs[nibbles[2]];
                    break;
                case ADD:
                    DEBUG_PRINTF("add\n");
                    bool result = cpu->regs[nibbles[1]] > UCHAR_MAX - cpu->regs[nibbles[2]];
                    cpu->regs[nibbles[1]] = cpu->regs[nibbles[1]] + cpu->regs[nibbles[2]];
                    cpu->regs[0xF] = result ? 1 : 0;
                    break;
                case SUB:
                    DEBUG_PRINTF("subtract\n");
                    uint8_t tmp = cpu->regs[nibbles[1]];
                    cpu->regs[nibbles[1]] = cpu->regs[nibbles[1]] - cpu->regs[nibbles[2]];
                    cpu->regs[0xF] = tmp >= cpu->regs[nibbles[2]] ? 1 : 0;
                    break;
                case REVERSE_SUB:
                    DEBUG_PRINTF("reverse subtract\n");
                    uint8_t tmp2 = cpu->regs[nibbles[1]];
                    cpu->regs[nibbles[1]] = cpu->regs[nibbles[2]] - cpu->regs[nibbles[1]];
                    cpu->regs[0xF] = cpu->regs[nibbles[2]] >= tmp2 ? 1 : 0;
                    break;
                case L_SHIFT:
                    DEBUG_PRINTF("shift left\n");
                    uint8_t lshifted_bit = cpu->regs[nibbles[1]] >> 7 & 1;
                    cpu->regs[nibbles[1]] = cpu->regs[nibbles[1]] << 1;
                    cpu->regs[0xF] = lshifted_bit;
                    break;
                case R_SHIFT:
                    DEBUG_PRINTF("shift right\n");
                    uint8_t rshifted_bit = cpu->regs[nibbles[1]] & 1;
                    cpu->regs[nibbles[1]] = cpu->regs[nibbles[1]] >> 1;
                    cpu->regs[0xF] = rshifted_bit;
                    break;
                default:
                    fprintf(stderr, "unknown arithmetic/logic instruction: %04x\n", i);
            }
            break;
        }
        case JMP_OFF:
            DEBUG_PRINTF("jump with offset\n");
            cpu->PC = (nibbles[1] << 8 | nibbles[2] << 4 | nibbles[3]) + cpu->regs[0x0];
            break;
        case RAND:
            DEBUG_PRINTF("random number\n");
            cpu->regs[nibbles[1]] = rand() & (nibbles[2] << 4 | nibbles[3]);
            break;
        case OTHER:
            switch (nibbles[2] << 4 | nibbles[3]) {
                case TIMER_GET:
                    DEBUG_PRINTF("get timer\n");
                    cpu->regs[nibbles[1]] = delay_timer_get(cpu);
                    break;
                case TIMER_SET:
                    DEBUG_PRINTF("set timer\n");
                    delay_timer_set(cpu,cpu->regs[nibbles[1]]);
                    break;
                case SOUND_TIMER_SET:
                    DEBUG_PRINTF("set sound timer\n");
                    cpu->sound_clock = cpu->regs[nibbles[1]];
                    break;
                case ADD_IR:
                    DEBUG_PRINTF("add to index register\n");
                    uint16_t IR_tmp = cpu->IR;
                    cpu->IR += cpu->regs[nibbles[1]];
                    cpu->regs[0xF] = IR_tmp + cpu->regs[nibbles[1]] > 0x1000 ? 1 : 0;
                    break;
                case BINARY_DECIMAL_CONVERSION:
                    DEBUG_PRINTF("binary decimal converison\n");
                    unsigned char num = cpu->regs[nibbles[1]];
                    for (int j = 2; j >= 0; j--) {
                        cpu->ram[cpu->IR + j] = num % 10;
                        num /= 10;
                    }
                    break;
                case MEM_STORE: {
                    DEBUG_PRINTF("store registers in memory\n");
                    unsigned char *addr = &cpu->ram[cpu->IR];
                    int j = 0;
                    while (j <= nibbles[1]) {
                        *addr++ = cpu->regs[j];
                        j++;
                    }
                    break;
                }
                case MEM_LOAD: {
                    DEBUG_PRINTF("load from memory to registers\n");
                    unsigned char* addr = &cpu->ram[cpu->IR];
                    int j = 0;
                    while (j <= nibbles[1]) {
                        cpu->regs[j] = *addr++;
                        j++;
                    }
                    break;
                }
                case GET_KEY:
                    DEBUG_PRINTF("get key\n");
                    if (pressed_key_index == '\0') {
                        for (int j = 0; j < (sizeof(cpu->keypad) / sizeof(cpu->keypad[0])); j++) {
                            if (cpu->keypad[j]) {
                                pressed_key_index = j;
                                break;
                            }
                        }
                    } else if (!cpu->keypad[pressed_key_index]) {
                        cpu->regs[nibbles[1]] = cpu->KEY_VALUES[pressed_key_index];
                        pressed_key_index = '\0';
                        return;
                    }
                    cpu->PC -= 2;
                    break;
                case FONT_CHAR:
                    cpu->IR = cpu->font[cpu->regs[nibbles[1]]];
                    break;
                default:
                    fprintf(stderr, "invalid operation: %04x\n", i);
            }
            break;
        case CALL:
            DEBUG_PRINTF("call\n");
            *cpu->SP++ = cpu->PC;
            cpu->PC = nibbles[1] << 8 | nibbles[2] << 4 | nibbles[3];
            break;
        case SKIP_IF_KEY:
            DEBUG_PRINTF("skip if key\n");
            switch (nibbles[2] << 4 | nibbles[3]) {
                case KEY_DOWN:
                    if (cpu->keypad[key_to_index(cpu->regs[nibbles[1]])]) {
                        cpu->PC += 2;
                    }
                    break;
                case KEY_NDOWN:
                    if (!cpu->keypad[key_to_index(cpu->regs[nibbles[1]])]) {
                        cpu->PC += 2;
                    }
                    break;
                default:
                    fprintf(stderr, "invalid skip if key operation: %04x\n", i);
                    break;
            }
            break;
        default:
            fprintf(stderr, "unknown instrution: %04x\n", i);
    }
}
