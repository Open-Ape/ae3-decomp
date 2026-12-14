#include "common.h"
#include "m2c_macros.h"
s32 func_0036252C(s32 *, s128, s32, s32, s32, s32, s32, f32);
s32 func_0037052C();
s32 func_003705AC(void);

s32 func_0018C12C(s32 *arg0, M2C_UNK *arg1, s128 *arg2, f32 fparg0) {
    s32 temp_v0;

    if ((u8)func_0037052C(*arg0)) {
        *arg0 = func_003705AC();
    }
    temp_v0 = func_0036252C(arg1, *arg2, 0x40, 0x40, 1, 0, 0, fparg0);
    *arg0 = temp_v0;
    func_0037052C(temp_v0);
    return func_0037052C(*arg0) & 0xFF;
}
