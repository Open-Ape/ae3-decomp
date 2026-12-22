#include "common.h"
#include "m2c_macros.h"

s32 func_0057141C(void *, void *, s32, s32);        /* extern */

s32 func_005711E8(void *arg0, s32 arg1) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x30) != 0) {
        return func_0057141C(arg0 + 8, arg0, arg0 + 0x10, arg1);
    }
    return 0;
}
