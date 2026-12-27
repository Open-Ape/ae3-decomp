#include "common.h"
#include "m2c_macros.h"

M2C_UNK soundMonitor_initStatics(M2C_UNK, M2C_UNK);

/* Runs once before the game starts and makes the static text of this file. */
void soundMonitor_runInitStatics(void) {
    soundMonitor_initStatics(1, 0xFFFF);
}
