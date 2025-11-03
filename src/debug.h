#ifndef DEBUG_H
#define DEBUG_H
    #include<stdio.h>
    #ifdef DEBUG
        #define DEBUG_PRINTF(...) printf(__VA_ARGS__)
    #else
        #define DEBUG_PRINTF(...) (void)0
    #endif //DEBUG
#endif //DEBUG_H

