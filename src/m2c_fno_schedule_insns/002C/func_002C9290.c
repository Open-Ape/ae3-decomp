/* matching device: -fno-schedule-insns preserves the instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"
void func_002C61F8(void *);
void func_002C773C(void *, s32, f32);
extern f32 D_00635488;

void func_002C9290(void *arg0) {
    f32 temp_f1;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x23C);
    if (temp_f1 == 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x248) = 5.0f;
    }
    M2C_FIELD(arg0, f32 *, 0x23C) = (f32) (temp_f1 + D_00635488);
    func_002C773C(arg0, 0x03030303, 0.3f);
    func_002C61F8(arg0);
    if (M2C_FIELD(arg0, f32 *, 0x23C) > 4.0f) {
        M2C_FIELD(arg0, f32 *, 0x23C) = 0.0f;
        M2C_FIELD(arg0, f32 *, 0x22C) = 0.2f;
        M2C_FIELD(arg0, f32 *, 0x268) = 0.8f;
        M2C_FIELD(arg0, f32 *, 0x26C) = -1.0f;
        M2C_FIELD(arg0, s32 *, 0x288) = 0x10;
    }
}
