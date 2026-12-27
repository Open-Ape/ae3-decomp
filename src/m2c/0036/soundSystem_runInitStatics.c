#include "common.h"
#include "m2c_macros.h"

M2C_UNK soundSystem_initStatics(M2C_UNK, M2C_UNK);

/* Start-up function of this file: has its static objects made before the game begins. */
void soundSystem_runInitStatics(void) {
    soundSystem_initStatics(1, 0xFFFF);
}
