/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"
#include "m2c_macros.h"
f32 func_0044C3A8();                         /* extern */
u128 func_0047DACC(u128, f32);                   /* extern */

void func_0058D700(void *arg0) {
    f32 temp_f0;
    s128 temp_v0;
    void *var_s0;

    var_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(var_s0, s32 *, 0x8B8) = 0;
    temp_v0 = func_0047DACC((s128)0, 0.0f);
    M2C_FIELD(var_s0, s128 *, 0x220) = temp_v0;
    M2C_FIELD(var_s0, s128 *, 0x210) = temp_v0;
    M2C_FIELD(var_s0, s128 *, 0x230) = temp_v0;
    M2C_FIELD(var_s0, f32 *, 0x204) = 0.0f;
    M2C_FIELD(var_s0, f32 *, 0x200) = 0.0f;
    temp_f0 = func_0044C3A8((s128)0);
    M2C_FIELD(var_s0, f32 *, 0x240) = 0.0f;
    M2C_FIELD(var_s0, f32 *, 0x244) = 0.0f;
    M2C_FIELD(var_s0, f32 *, 0x250) = temp_f0;
    M2C_FIELD(var_s0, f32 *, 0x24C) = temp_f0;
    M2C_FIELD(var_s0, f32 *, 0x254) = temp_f0;
}
