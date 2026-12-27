#include "common.h"
#include "m2c_macros.h"

M2C_UNK entitySounds_initStatics(M2C_UNK, M2C_UNK);

/* Builds the static objects of this file at the start of the program. */
void entitySounds_runInitStatics(void) {
    entitySounds_initStatics(1, 0xFFFF);
}
