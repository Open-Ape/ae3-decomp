#include "common.h"

/* Runs at the end of the program and frees the list of this file. */
void spuMemory_destroyStatics(void) {
    spuMemory_initStatics(0, 0xFFFF);
}
