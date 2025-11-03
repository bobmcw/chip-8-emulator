#include "instruction.h"

#include <limits.h>
#include <stdlib.h>

#include "debug.h"
#include "globals.h"
#include "keypad.h"
#include "timer.h"

instruction fetch_instruction(void) {
    instruction i = *(ram + PC);
    i = i << 8;
    i = i | *(ram + PC + 1);
    PC += 2;
    return i;
}

void execute_instruction(instruction i) {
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
                for (int i = 0; i < sizeof(screen) / sizeof(screen[0]); i++) {
                    for (int j = 0; j < sizeof(screen[0]) / sizeof(screen[0][0]); j++) {
                        screen[i][j] = false;
                    }
                }
            } else if (i == RETURN) {
                DEBUG_PRINTF("return\n");
                PC = *--SP;
            } else {
                fprintf(stderr,"invalid instruction: %04x\n", i);
            }
            break;
        case JMP:
            DEBUG_PRINTF("jump\n");
            PC = nibbles[1] << 8 | nibbles[2] << 4 | nibbles[3];
            break;
        case SET_REG:
            DEBUG_PRINTF("set register\n");
            regs[nibbles[1]] = nibbles[2] << 4 | nibbles[3];
            break;
        case ADD_REG:
            DEBUG_PRINTF("add to register\n");
            regs[nibbles[1]] += nibbles[2] << 4 | nibbles[3];
            break;
        case SET_IR:
            DEBUG_PRINTF("set index register\n");
            IR = nibbles[1] << 8 | nibbles[2] << 4 | nibbles[3];
            break;
        case DRW: {
            DEBUG_PRINTF("draw sprite\n");
            unsigned char original_x = (regs[nibbles[1]] % 63);
            unsigned char x = original_x;
            unsigned char y = (regs[nibbles[2]] % 31);
            unsigned char n = nibbles[3];
            regs[0xF] = 0;
            for (int j = 0; j < n; j++) {
                //fetch the current byte of the sprite
                unsigned char byte = ram[IR + j];
                while (byte != 0) {
                    if (x > 63)
                        break;
                    if (byte & 1 << (CHAR_BIT - 1)) {
                        if (screen[x][y]) {
                            regs[0xF] = 1;
                            screen[x][y] = false;
                        } else {
                            screen[x][y] = true;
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
            break;
        }
        case SKIP_EQ:
            DEBUG_PRINTF("skip if equal\n");
            if (regs[nibbles[1]] == ((nibbles[2] << 4) | nibbles[3])) PC += 2;
            break;
        case SKIP_NEQ:
            DEBUG_PRINTF("skip if not equal\n");
            if (regs[nibbles[1]] != ((nibbles[2] << 4) | nibbles[3])) PC += 2;
            break;
        case SKIP_CMP_EQ:
            DEBUG_PRINTF("skip if register comparison equal\n");
            if (regs[nibbles[1]] == regs[nibbles[2]]) PC += 2;
            break;
        case SKIP_CMP_NEQ:
            DEBUG_PRINTF("skip if register comparison not equal\n");
            if (regs[nibbles[1]] != regs[nibbles[2]]) PC += 2;
            break;
        case ARITH_LOGIC: {
            switch (nibbles[3]) {
                case SET:
                    DEBUG_PRINTF("set value of one register to value of another\n");
                    regs[nibbles[1]] = regs[nibbles[2]];
                    break;
                case BOR:
                    DEBUG_PRINTF("binary or\n");
                    regs[nibbles[1]] = regs[nibbles[1]] | regs[nibbles[2]];
                    break;
                case BAND:
                    DEBUG_PRINTF("binary and\n");
                    regs[nibbles[1]] = regs[nibbles[1]] & regs[nibbles[2]];
                    break;
                case XOR:
                    DEBUG_PRINTF("exclusive or\n");
                    regs[nibbles[1]] = regs[nibbles[1]] ^ regs[nibbles[2]];
                    break;
                case ADD:
                    DEBUG_PRINTF("add\n");
                    bool result = regs[nibbles[1]] > UCHAR_MAX - regs[nibbles[2]];
                    regs[nibbles[1]] = regs[nibbles[1]] + regs[nibbles[2]];
                    regs[0xF] = result ? 1 : 0;
                    break;
                case SUB:
                    DEBUG_PRINTF("subtract\n");
                    uint8_t tmp = regs[nibbles[1]];
                    regs[nibbles[1]] = regs[nibbles[1]] - regs[nibbles[2]];
                    regs[0xF] = tmp >= regs[nibbles[2]] ? 1 : 0;
                    break;
                case REVERSE_SUB:
                    DEBUG_PRINTF("reverse subtract\n");
                    uint8_t tmp2 = regs[nibbles[1]];
                    regs[nibbles[1]] = regs[nibbles[2]] - regs[nibbles[1]];
                    regs[0xF] = regs[nibbles[2]] >= tmp2 ? 1 : 0;
                    break;
                case L_SHIFT:
                    DEBUG_PRINTF("shift left\n");
                    uint8_t lshifted_bit = regs[nibbles[1]] >> 7 & 1;
                    regs[nibbles[1]] = regs[nibbles[1]] << 1;
                    regs[0xF] = lshifted_bit;
                    break;
                case R_SHIFT:
                    DEBUG_PRINTF("shift right\n");
                    uint8_t rshifted_bit = regs[nibbles[1]] & 1;
                    regs[nibbles[1]] = regs[nibbles[1]] >> 1;
                    regs[0xF] = rshifted_bit;
                    break;
                default:
                    fprintf(stderr, "unknown arithmetic/logic instruction: %04x\n", i);
            }
            break;
        }
        case JMP_OFF:
            DEBUG_PRINTF("jump with offset\n");
            PC = (nibbles[1] << 8 | nibbles[2] << 4 | nibbles[3]) + regs[0x0];
            break;
        case RAND:
            DEBUG_PRINTF("random number\n");
            regs[nibbles[1]] = rand() & (nibbles[2] << 4 | nibbles[3]);
            break;
        case OTHER:
            switch (nibbles[2] << 4 | nibbles[3]) {
                case TIMER_GET:
                    DEBUG_PRINTF("get timer\n");
                    regs[nibbles[1]] = delay_timer_get();
                    break;
                case TIMER_SET:
                    DEBUG_PRINTF("set timer\n");
                    delay_timer_set(regs[nibbles[1]]);
                    break;
                case SOUND_TIMER_SET:
                    DEBUG_PRINTF("set sound timer\n");
                    sound_clock = regs[nibbles[1]];
                    break;
                case ADD_IR:
                    DEBUG_PRINTF("add to index register\n");
                    uint16_t IR_tmp = IR;
                    IR += regs[nibbles[1]];
                    regs[0xF] = IR_tmp + regs[nibbles[1]] > 0x1000 ? 1 : 0;
                    break;
                case BINARY_DECIMAL_CONVERSION:
                    DEBUG_PRINTF("binary decimal converison\n");
                    unsigned char num = regs[nibbles[1]];
                    for (int j = 2; j >= 0; j--) {
                        ram[IR + j] = num % 10;
                        num /= 10;
                    }
                    break;
                case MEM_STORE: {
                    DEBUG_PRINTF("store registers in memory\n");
                    unsigned char *addr = &ram[IR];
                    int j = 0;
                    while (j <= nibbles[1]) {
                        *addr++ = regs[j];
                        j++;
                    }
                    break;
                }
                case MEM_LOAD: {
                    DEBUG_PRINTF("load from memory to registers\n");
                    unsigned char *addr = &ram[IR];
                    int j = 0;
                    while (j <= nibbles[1]) {
                        regs[j] = *addr++;
                        j++;
                    }
                    break;
                }
                case GET_KEY:
                    DEBUG_PRINTF("get key\n");
                    if (pressed_key_index == '\0') {
                        for (int j = 0; j < (sizeof(keypad) / sizeof(keypad[0])); j++) {
                            if (keypad[j]) {
                                pressed_key_index = j;
                                break;
                            }
                        }
                    } else if (!keypad[pressed_key_index]) {
                        regs[nibbles[1]] = KEY_VALUES[pressed_key_index];
                        pressed_key_index = '\0';
                        return;
                    }
                    PC -= 2;
                    break;
                case FONT_CHAR:
                    IR = font[nibbles[1]];
                    break;
                default:
                    fprintf(stderr, "invalid operation: %04x\n", i);
            }
            break;
        case CALL:
            DEBUG_PRINTF("call\n");
            *SP++ = PC;
            PC = nibbles[1] << 8 | nibbles[2] << 4 | nibbles[3];
            break;
        case SKIP_IF_KEY:
            DEBUG_PRINTF("skip if key\n");
            switch (nibbles[2] << 4 | nibbles[3]) {
                case KEY_DOWN:
                    if (keypad[key_to_index(regs[nibbles[1]])]) {
                        PC += 2;
                    }
                    break;
                case KEY_NDOWN:
                    if (!keypad[key_to_index(regs[nibbles[1]])]) {
                        PC += 2;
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
