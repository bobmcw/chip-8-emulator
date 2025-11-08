#include "timer.h"
#include <time.h>

#include "chip8.h"

#define MS_60HZ_TICK (1000.0 / 60.0) //how many ms between timer updates to achieve 60Hz

static clock_t before = 0;

void update_timers(chip8_t* cpu) {
    double delta = (double) (clock() - before) * 1000 / CLOCKS_PER_SEC;
    if (delta >= MS_60HZ_TICK) {
        while (delta >= MS_60HZ_TICK) {
            delta -= MS_60HZ_TICK;
            if (cpu->delay_clock != 0) cpu->delay_clock--;
            if (cpu->sound_clock != 0) cpu->sound_clock--;
            before += (clock_t) MS_60HZ_TICK * (CLOCKS_PER_SEC/1000);
        }
    }
}

uint8_t delay_timer_get(chip8_t* cpu) {
    return cpu->delay_clock;
}

void delay_timer_set(chip8_t* cpu, uint8_t val) {
    cpu->delay_clock = val;
}

uint8_t sound_timer_get(chip8_t* cpu) {
    return cpu->sound_clock;
}
