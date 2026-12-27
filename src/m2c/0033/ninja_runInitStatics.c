#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK ninja_initStatics(M2C_UNK, M2C_UNK);

/* Runs the ninja initializer at startup to prepare the flight colors. */
void ninja_runInitStatics(void) {
    ninja_initStatics(1, 0xFFFF);
}
