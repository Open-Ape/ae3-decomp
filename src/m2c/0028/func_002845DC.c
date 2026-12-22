#include "common.h"
#include "m2c_macros.h"

extern void *D_0064ADF0;

s32 func_002845DC(s32 arg0) {
    return M2C_FIELD((((arg0 & 7) * 8) + D_0064ADF0), s32 *, 0x1D8);
}
