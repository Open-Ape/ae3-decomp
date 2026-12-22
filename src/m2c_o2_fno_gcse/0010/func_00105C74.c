/* matching device: -fno-gcse preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"

s32 func_001C55B4(void **, s32);
f32 func_00105A18(s32, s32);
s32 func_00105C24(f32 *, s32, f32);

s32 func_00105C74(void **owner, s32 idx, f32 fparg0) {
    f32 sp[10];
    f32 *var_s1;
    f32 temp_f0;
    s32 var_s0;
    void *temp_s2;

    var_s0 = 0;
    var_s1 = sp;
    temp_s2 = (void *)func_001C55B4(owner, idx);
    do {
        temp_f0 = func_00105A18((s32)temp_s2 + 0x24, var_s0);
        var_s0 += 1;
        *var_s1 = temp_f0 * M2C_FIELD(temp_s2, f32 *, 0x20);
        var_s1 += 1;
    } while (var_s0 < 0xA);
    return func_00105C24(sp, 0xA, fparg0);
}
