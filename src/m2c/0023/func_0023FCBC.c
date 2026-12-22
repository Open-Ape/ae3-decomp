#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023FBB8(s32, s32, s32, f32);          /* extern */
s32 func_0028A31C();                                /* extern */
s32 func_0028A4DC(s32, s32);                        /* extern */

void func_0023FCBC(s32 arg0, s32 arg1, s32 arg2, f32 fparg0) {
    s32 temp_s1;
    s32 temp_v0;

    temp_v0 = func_0028A31C();
    temp_s1 = func_0028A4DC(temp_v0, arg1);
    func_0023FBB8(arg0, temp_s1, func_0028A4DC(temp_v0, arg2), fparg0);
}
