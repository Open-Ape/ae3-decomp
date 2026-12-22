#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002C6484();                      /* extern */
M2C_UNK func_002C773C(void *, s32, f32);            /* extern */
extern f32 D_00635488;

void func_002C916C(void *arg0) {
    f32 temp_f1;

    func_002C6484(arg0);
    func_002C773C(arg0, 0x03030303, 0.300000012f);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x23C) + D_00635488;
    M2C_FIELD(arg0, f32 *, 0x23C) = temp_f1;
    if ((M2C_FIELD(arg0, f32 *, 0x268) < 0.0f) && (2.0f < temp_f1)) {
        M2C_FIELD(arg0, f32 *, 0x23C) = 0.0f;
        M2C_FIELD(arg0, s32 *, 0x294) = 0;
        M2C_FIELD(arg0, s32 *, 0x288) = 4;
    }
}
