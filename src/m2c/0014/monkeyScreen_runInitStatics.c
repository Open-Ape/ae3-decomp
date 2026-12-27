#include "common.h"
#include "m2c_macros.h"

M2C_UNK monkeyScreen_initStatics(M2C_UNK, M2C_UNK);

/* Runs once at program start and prepares the static vectors of the monkey screen. */
void monkeyScreen_runInitStatics(void) {
    monkeyScreen_initStatics(1, 0xFFFF);
}
