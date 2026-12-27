#include "common.h"
#include "m2c_macros.h"

M2C_UNK debugDraw_initStatics(M2C_UNK, M2C_UNK);

/* Starts the set-up of the constants of the debug drawing; called through the start-up list before main. */
void debugDraw_runInitStatics(void) {
    debugDraw_initStatics(1, 0xFFFF);
}
