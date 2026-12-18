#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
f32 func_001044B8(void *, s32);

void func_00496AC4(void *arg0) {
    s32 mode;

    mode = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        mode = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (mode) {
    case 1:
        M2C_FIELD(arg0, f32 *, 0x124) = (f32) (M2C_FIELD(arg0, f32 *, 0x124) - 0.1f);
        if (func_001044B8(arg0, 1) > 1.0f) {
            func_00104470(arg0, 1);
        }
        return;
    case 0:
        func_00104470(arg0, 1);
        return;
    case -1:
        return;
    default:
        return;
    case 2:
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, f32 *, 0x6C) = 6.0f;
        break;
    case 3:
        func_001043E8(arg0, 2, 1);
        return;
    }
}
