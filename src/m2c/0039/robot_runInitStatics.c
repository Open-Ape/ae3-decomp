#include "common.h"
#include "m2c_macros.h"

M2C_UNK robot_initStatics(M2C_UNK, M2C_UNK);

/* Called once at the start of the program to set up the static objects of this file. */
void robot_runInitStatics(void) {
    robot_initStatics(1, 0xFFFF);
}
