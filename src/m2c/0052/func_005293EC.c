#include "common.h"
#include "m2c_macros.h"

s32 func_0036F508();
extern M2C_UNK D_00698E48;

void func_005293EC(void *arg0) {
    M2C_UNK *var_s0;
    f32 var_f20;
    s32 var_s1;
    s32 var_s3;
    void *temp_t5;
    void *temp_t6;
    void *var_s2;

    M2C_FIELD(arg0, s32 *, 0x8C) = 0;
    var_s2 = arg0;
    var_s3 = 0;
    M2C_FIELD(arg0, f32 *, 0x88) = 1.0f;
    do {
        temp_t5 = var_s2 + 8;
        temp_t6 = (void *)((var_s3 * 4) + (u32)temp_t5);
        var_s0 = &D_00698E48;
        M2C_FIELD(temp_t6, f32 *, 0x90) = 1.0f;
        var_s0 = &D_00698E48;
        M2C_FIELD(temp_t6, s32 *, 0xB0) = 0;
        M2C_FIELD((var_s3 + (u32)var_s2), _Bool *, 0x90) = 0;
        M2C_FIELD(temp_t6, f32 *, 0xD0) = 1.0f;
        M2C_FIELD(temp_t6, s32 *, 0xF0) = 0;
        var_s1 = var_s3 * 8;
        var_s1 = (s32) (var_s1 + temp_t5);
        var_f20 = 0.01f;
        var_s3 += 1;
        M2C_FIELD(var_s1, f32 *, 0x110) = (f32) ((f32) func_0036F508(&D_00698E48, 0, 0x13A) * 0.01f);
        M2C_FIELD(var_s1, f32 *, 0x114) = (f32) ((f32) func_0036F508(&D_00698E48, 0, 0x13A) * 0.01f);
    } while (var_s3 < 8);
}
