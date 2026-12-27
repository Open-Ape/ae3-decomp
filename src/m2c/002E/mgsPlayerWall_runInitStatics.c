#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsPlayerWall_initStatics(M2C_UNK, M2C_UNK);

/* Runs the set-up of this file's static objects when the program starts. */
void mgsPlayerWall_runInitStatics(void) {
    mgsPlayerWall_initStatics(1, 0xFFFF);
}
