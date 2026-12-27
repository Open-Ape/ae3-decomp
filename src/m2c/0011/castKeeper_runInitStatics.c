#include "common.h"
#include "m2c_macros.h"

M2C_UNK castKeeper_initStatics(M2C_UNK, M2C_UNK);

/* Entry of the start-up list that prepares the static objects of this file. */
void castKeeper_runInitStatics(void) {
    castKeeper_initStatics(1, 0xFFFF);
}
