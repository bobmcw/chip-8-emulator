#include "clock.h"
#include <stdio.h>
#include <time.h>
#include <unistd.h>

#include "chip8.h"

void add_timespec(struct timespec *result, const struct timespec *a, const struct timespec *b) {
    result->tv_sec = a->tv_sec + b->tv_sec;
    result->tv_nsec = a->tv_nsec + b->tv_nsec;

    // Handle nanosecond overflow (>= 1 billion)
    if (result->tv_nsec >= 1000000000L) {
        result->tv_sec++;
        result->tv_nsec -= 1000000000L;
    }
}

void run_at_frequency(const unsigned int freq, void (*func)(chip8_t* cpu), chip8_t* cpu) {
    // Static variables to persist state between function calls
    static struct timespec next_run_time;
    static int is_initialized = 0;

    if (freq == 0) {
        fprintf(stderr, "Error: Frequency cannot be 0.\n");
        return;
    }

    // --- 1. Initialize on first run ---
    // If this is the first time, set the next run time to "now"
    if (!is_initialized) {
        if (clock_gettime(CLOCK_MONOTONIC, &next_run_time) == -1) {
            perror("clock_gettime failed");
            return;
        }
        is_initialized = 1;
    }

    // --- 2. Calculate the period ---
    double period_sec = 1.0 / (double)freq;
    struct timespec period_ts;
    period_ts.tv_sec = (time_t)period_sec;
    period_ts.tv_nsec = (long)((period_sec - (double)period_ts.tv_sec) * 1e9);

    // --- 3. Get current time ---
    struct timespec current_time;
    if (clock_gettime(CLOCK_MONOTONIC, &current_time) == -1) {
        perror("clock_gettime failed");
        return;
    }

    // --- 4. Check if it's time to run ---
    // Keep running the task as long as we are "behind" schedule
    while (current_time.tv_sec > next_run_time.tv_sec ||
           (current_time.tv_sec == next_run_time.tv_sec && current_time.tv_nsec >= next_run_time.tv_nsec))
    {
        // --- 5. Run the user's function ---
        func(cpu);

        // --- 6. Calculate the *next* absolute run time ---
        add_timespec(&next_run_time, &next_run_time, &period_ts);
    }
}