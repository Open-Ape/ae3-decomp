#include "common.h"
#include "m2c_macros.h"

M2C_UNK srb_initStatics(M2C_UNK, M2C_UNK);

/* Runs the robot static initializer during program startup. */
void srb_runInitStatics(void) {
    srb_initStatics(1, 0xFFFF);
}
