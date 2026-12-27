#include "common.h"
#include "m2c_macros.h"

M2C_UNK tableBase_initStatics(M2C_UNK, M2C_UNK);

/* Frees the reader for exdb files at the end of the program. */
void tableBase_destroyStatics(void) {
    tableBase_initStatics(0, 0xFFFF);
}
