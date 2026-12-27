#include "common.h"
#include "m2c_macros.h"

M2C_UNK rope_initStatics(M2C_UNK, M2C_UNK);

/* Sets the constant of the ropes at the start of the program. */
void rope_runInitStatics(void) {
    rope_initStatics(1, 0xFFFF);
}
