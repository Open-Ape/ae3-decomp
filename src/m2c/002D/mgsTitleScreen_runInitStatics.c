#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsTitleScreen_initStatics(M2C_UNK, M2C_UNK);

/* Has the tables of colours and dances filled; called once when the program starts. */
void mgsTitleScreen_runInitStatics(void) {
    mgsTitleScreen_initStatics(1, 0xFFFF);
}
