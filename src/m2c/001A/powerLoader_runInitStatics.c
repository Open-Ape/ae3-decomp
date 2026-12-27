#include "common.h"
#include "m2c_macros.h"

M2C_UNK powerLoader_initStatics(M2C_UNK, M2C_UNK);

/* Runs the PowerLoader name and motion table initializer at startup. */
void powerLoader_runInitStatics(void) {
    powerLoader_initStatics(1, 0xFFFF);
}
