#include "common.h"
#include "m2c_macros.h"

M2C_UNK entitySounds_initStatics(M2C_UNK, M2C_UNK);

/* Destroys the static objects of this file at the end of the program. */
void entitySounds_destroyStatics(void) {
    entitySounds_initStatics(0, 0xFFFF);
}
