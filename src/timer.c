#include "timer.h"
#include <time.h>

#include "globals.h"

#define MS_60HZ_TICK (1000.0 / 60.0) //how many ms between timer updates to achieve 60Hz

static clock_t before = 0;

void update_timers(void) {
    double delta = (double) (clock() - before) * 1000 / CLOCKS_PER_SEC;
    if (delta >= MS_60HZ_TICK) {
        while (delta >= MS_60HZ_TICK) {
            delta -= MS_60HZ_TICK;
            if (delay_clock != 0) delay_clock--;
            if (sound_clock != 0) sound_clock--;
            before += (clock_t) MS_60HZ_TICK * (CLOCKS_PER_SEC/1000);
        }
    }
}

uint8_t delay_timer_get(void) {
    return delay_clock;
}

void delay_timer_set(uint8_t val) {
    delay_clock = val;
}

uint8_t sound_timer_get(void) {
    return sound_clock;
}
