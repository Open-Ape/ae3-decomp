#include "common.h"
#include "m2c_macros.h"

extern void *D_00693D20;

void func_002D98DC(void) {
    if (D_00693D20 != NULL) {
        M2C_FIELD(D_00693D20, s32 *, 0x1D0) = 1;
    }
}
