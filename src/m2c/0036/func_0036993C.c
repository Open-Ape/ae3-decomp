#include "common.h"
#include "m2c_macros.h"

int func_00369884();

void func_0036993C(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 4) == 0) {
        /* always 0; the original leaves the result register open on the other path */
        func_00369884();
    }
}
