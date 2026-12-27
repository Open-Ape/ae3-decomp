#include "common.h"
#include "m2c_macros.h"

M2C_UNK skyGenerator_initStatics(M2C_UNK, M2C_UNK);

/* Runs the sky generator's static initializer at program startup. */
void skyGenerator_runInitStatics(void) {
    skyGenerator_initStatics(1, 0xFFFF);
}
