#include "common.h"
#include "m2c_macros.h"

M2C_UNK musicScreen_initStatics(M2C_UNK, M2C_UNK);

/* Entry in the start-up list that prepares the static objects of this file. */
void musicScreen_runInitStatics(void) {
    musicScreen_initStatics(1, 0xFFFF);
}
