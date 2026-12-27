#include "common.h"
#include "m2c_macros.h"

M2C_UNK srb_initStatics(M2C_UNK, M2C_UNK);

/* Releases the shared robot picture stream at program shutdown. */
void srb_destroyStatics(void) {
    srb_initStatics(0, 0xFFFF);
}
