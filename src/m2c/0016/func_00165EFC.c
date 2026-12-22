#include "common.h"
#include "m2c_macros.h"

f32 dptofp(s32);                                    /* extern */
s32 func_001659B8();          /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
s32 func_00428C30();                          /* extern */

s32 func_00165EFC(void **arg0, void *arg1) {
    u8 sp[0x80];
    s32 var_s0;
    s32 var_s2;

    var_s0 = M2C_FIELD(arg1, s32 *, 0x20);
    var_s2 = func_001659B8(var_s0, sp, NULL);
    M2C_FIELD(*arg0, void (**)(void **, f32), 0x1C)(arg0, dptofp(func_00428C30(sp)));
    M2C_FIELD(arg1, s32 *, 0x20) = var_s0 + var_s2;
    return 1;
}
