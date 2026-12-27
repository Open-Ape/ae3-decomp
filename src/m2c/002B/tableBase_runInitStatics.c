#include "common.h"
#include "m2c_macros.h"

M2C_UNK tableBase_initStatics(M2C_UNK, M2C_UNK);

/* Makes the reader for exdb files at the start of the program. */
void tableBase_runInitStatics(void) {
    tableBase_initStatics(1, 0xFFFF);
}
