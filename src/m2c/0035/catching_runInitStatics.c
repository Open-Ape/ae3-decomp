#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK catching_initStatics(M2C_UNK, M2C_UNK);

/* Runs the start of the static objects of this file; called once at the start of the program. */
void catching_runInitStatics(void) {
    catching_initStatics(1, 0xFFFF);
}
