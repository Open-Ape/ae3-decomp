#include "common.h"
#include "m2c_macros.h"

M2C_UNK textMemory_initStatics(M2C_UNK, M2C_UNK);

/* Run at the start of the program to make the map of text memory in use. */
void textMemory_runInitStatics(void) {
    textMemory_initStatics(1, 0xFFFF);
}
