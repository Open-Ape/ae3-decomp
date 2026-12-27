#include "common.h"
#include "m2c_macros.h"

M2C_UNK sufo_initStatics(M2C_UNK, M2C_UNK);

/* Runs at program start and prepares the constant values and objects of the file for the monkey's flying saucer. */
void sufo_runInitStatics(void) {
    sufo_initStatics(1, 0xFFFF);
}
