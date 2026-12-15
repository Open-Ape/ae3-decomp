/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"
#include "m2c_macros.h"
s32 func_0027240C();                   /* extern */
u128 func_0037A948();                               /* extern */
extern s32 D_00649D60;

s128 func_005E4178(void *arg0, s32 arg1) {
    s128 var_v0;
    void *var_a1;
    void *var_v0_2;

    if (arg1 == 0) {
        var_v0_2 = M2C_FIELD(arg0, void **, 0x164);
        var_a1 = arg0 + 0x100;
        if (var_v0_2 != NULL) {
            goto block_2;
        }
        goto block_4;
    }
    if (arg1 == 1) {
        var_v0_2 = M2C_FIELD(arg0, void **, 0x168);
        if (var_v0_2 == NULL) {
            var_a1 = arg0 + 0x120;
block_4:
            var_v0 = M2C_FIELD((void *)func_0027240C(D_00649D60, var_a1), s128 *, 0x20);
        } else {
block_2:
            var_v0 = M2C_FIELD(var_v0_2, s128 *, 0x30);
        }
    } else {
        var_v0 = func_0037A948();
    }
    return var_v0;
}
