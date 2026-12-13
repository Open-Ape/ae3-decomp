#include "common.h"
#include "m2c_macros.h"

s32 func_001DC5E4(void *, void *, void *);

s32 func_001DCE90(u8 *arg0, u32 arg1, void *arg2) {
    s32 var_v0;

    if (arg1 < 0x10U) {
        var_v0 = func_001DC5E4(arg0, arg0 + (arg1 * 0x10) + 0x34, arg2);
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
