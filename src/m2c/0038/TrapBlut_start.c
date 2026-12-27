#include "common.h"
#include "m2c_macros.h"

void TrapBlut_stop();

/* Starts the command list from its first line, also if it is running already. */
void TrapBlut_start(void **arg0) {
    TrapBlut_stop(arg0);
    M2C_FIELD(*arg0, s32 *, 0x2C) = 0;
}
