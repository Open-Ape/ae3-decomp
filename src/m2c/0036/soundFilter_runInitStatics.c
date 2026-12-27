#include "common.h"
#include "m2c_macros.h"

M2C_UNK soundFilter_initStatics(M2C_UNK, M2C_UNK);

/* Runs once before the game starts and makes the lists of this file. */
void soundFilter_runInitStatics(void) {
    soundFilter_initStatics(1, 0xFFFF);
}
