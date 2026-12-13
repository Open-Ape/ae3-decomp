#include "common.h"
#include "m2c_macros.h"

void *func_00344D90(s32);                           /* extern */
f32 func_00344DC4(s32);                             /* extern */
s32 func_00344E14(s32);                             /* extern */
M2C_UNK func_003481B0(s32, f32);                    /* extern */
s32 func_00350970();                                /* extern */
M2C_UNK func_005AB26C(void *);                      /* extern */

void func_005AB1B8(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x20);
    if ((func_00344E14(temp_s0) == 0) && (func_00350970() == 0)) {
        M2C_FIELD(M2C_FIELD(M2C_FIELD(func_00344D90(temp_s0), void **, 8), void **, 0x148), f32 *, 0x34) = 0.7f;
    }
    if (M2C_FIELD(arg0, u8 *, 0x40) == 0) {
        if (func_00344DC4(temp_s0) >= 4.0f) {
            M2C_FIELD(arg0, u8 *, 0x40) = 1U;
            func_003481B0(temp_s0 + 0x3D0, 6.0f);
        }
    }
    func_005AB26C(arg0);
}
