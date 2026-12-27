#include "common.h"
#include "m2c_macros.h"

M2C_UNK soundFilter_initStatics(M2C_UNK, M2C_UNK);

/* Runs at the end of the program and destroys the lists of this file. */
void soundFilter_destroyStatics(void) {
    soundFilter_initStatics(0, 0xFFFF);
}
