#include "common.h"
#include "m2c_macros.h"

s32 func_0043FBA0();                                /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
s32 func_003FBCE8(); /* static */
extern s32 (*D_0072C610)(void *, s32, s32, s32);
extern M2C_UNK (*D_00746E40)();
extern s32 D_00746EC0[];

void func_003F68B8(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s3;

    temp_s3 = func_0043FBA0();
    D_00746EC0[arg0 * 6] = arg1;
    func_003FBCE8(6, arg0, arg1, arg2);
    if (temp_s3 != 0) {
        func_0043FBF0();
    }
}
