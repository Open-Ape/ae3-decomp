#include "common.h"

/* Runs once before the game starts and makes the empty list of this file. */
void spuMemory_runInitStatics(void) {
    spuMemory_initStatics(1, 0xFFFF);
}
