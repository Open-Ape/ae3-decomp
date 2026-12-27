#include "common.h"
#include "m2c_macros.h"

M2C_UNK elephant_initStatics(M2C_UNK, M2C_UNK);

/* Fills the static objects of the elephant file once at program start. */
void elephant_runInitStatics(void) {
    elephant_initStatics(1, 0xFFFF);
}
