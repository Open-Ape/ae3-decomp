#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK playerCamera_initStatics(M2C_UNK, M2C_UNK);

/* Sets up the static objects of this file at the start of the program. */
void playerCamera_runInitStatics(void) {
    playerCamera_initStatics(1, 0xFFFF);
}
