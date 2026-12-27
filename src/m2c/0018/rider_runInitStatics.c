#include "common.h"
#include "m2c_macros.h"

M2C_UNK rider_initStatics(M2C_UNK, M2C_UNK);

/* Runs the rider file's static initializer before gameplay. */
void rider_runInitStatics(void) {
    rider_initStatics(1, 0xFFFF);
}
