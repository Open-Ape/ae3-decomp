#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsStage_initStatics(M2C_UNK, M2C_UNK);

/* Entry of the start-up list for the static objects of this file. */
void mgsStage_runInitStatics(void) {
    mgsStage_initStatics(1, 0xFFFF);
}
