#include "common.h"
#include "m2c_macros.h"

M2C_UNK demoLauncher_initStatics(M2C_UNK, M2C_UNK);

/* Runs the static initialization of this file when the program starts. */
void demoLauncher_runInitStatics(void) {
    demoLauncher_initStatics(1, 0xFFFF);
}
