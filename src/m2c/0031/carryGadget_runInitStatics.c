#include "common.h"
#include "m2c_macros.h"

struct Name;
M2C_UNK carryGadget_initStatics(M2C_UNK, M2C_UNK);

/* Start-up entry of this file: has its static objects prepared before the game begins. */
void carryGadget_runInitStatics(void) {
    carryGadget_initStatics(1, 0xFFFF);
}
