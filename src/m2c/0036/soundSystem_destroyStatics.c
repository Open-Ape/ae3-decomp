#include "common.h"
#include "m2c_macros.h"

M2C_UNK soundSystem_initStatics(M2C_UNK, M2C_UNK);

/* Destroys the static objects of this file when the program ends. */
void soundSystem_destroyStatics(void) {
    soundSystem_initStatics(0, 0xFFFF);
}
