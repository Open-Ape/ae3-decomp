#include "common.h"
#include "m2c_macros.h"

M2C_UNK textMemory_initStatics(M2C_UNK, M2C_UNK);

/* Run at the end of the program to destroy the map of text memory in use. */
void textMemory_destroyStatics(void) {
    textMemory_initStatics(0, 0xFFFF);
}
