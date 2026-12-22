#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023FCBC(s32, s32, s32, f32);          /* extern */
s32 func_0028A31C();                                /* extern */
s32 func_0028A508(s32, M2C_UNK *);                  /* extern */

void func_0023FD3C(s32 arg0, M2C_UNK *arg1, M2C_UNK *arg2, f32 fparg0) {
    s32 temp_s1;
    s32 temp_v0;

    temp_v0 = func_0028A31C();
    temp_s1 = func_0028A508(temp_v0, arg1);
    func_0023FCBC(arg0, temp_s1, func_0028A508(temp_v0, arg2), fparg0);
}
