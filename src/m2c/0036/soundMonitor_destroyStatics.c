#include "common.h"
#include "m2c_macros.h"

M2C_UNK soundMonitor_initStatics(M2C_UNK, M2C_UNK);

/* Runs at the end of the program and releases the static text of this file. */
void soundMonitor_destroyStatics(void) {
    soundMonitor_initStatics(0, 0xFFFF);
}
