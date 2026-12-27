#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsMetal_initStatics(M2C_UNK, M2C_UNK);

/* Builds the static color table of the big robot's file at the start of the program. */
void mgsMetal_runInitStatics(void) {
    mgsMetal_initStatics(1, 0xFFFF);
}
