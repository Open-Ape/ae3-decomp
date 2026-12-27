#include "common.h"
#include "m2c_macros.h"

M2C_UNK wipe_initializeStatics(M2C_UNK, M2C_UNK);

void wipe_globalConstructor(void) {
    wipe_initializeStatics(1, 0xFFFF);
}
