#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK dress_initStatics(M2C_UNK, M2C_UNK);

/* Runs the dress initializer at startup to set up the energy pickup sound limiter. */
void dress_runInitStatics(void) {
    dress_initStatics(1, 0xFFFF);
}
