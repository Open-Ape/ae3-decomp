#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;
s32 func_00362178(const Name *);
M2C_UNK func_003622A8();
extern const Name D_006E40C0;
extern const Name D_006E40E0;

void func_004E48C0(void *arg0) {
    Name key;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f0_2;
    s32 temp_t7;

    if (M2C_FIELD(arg0, u8 *, 0x34) != 0) {
        if (((s32) M2C_FIELD(arg0, f32 *, 0x20) >= 0x3C) && (M2C_FIELD(arg0, u8 *, 0x3C) == 0)) {
            key = D_006E40C0;
            M2C_FIELD(arg0, s32 *, 0x40) = func_00362178(&key);
            M2C_FIELD(arg0, u8 *, 0x3C) = 1U;
        }
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x10);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x20);
        if (temp_f0 <= temp_f1) {
            M2C_FIELD(arg0, f32 *, 0x20) = temp_f0;
            M2C_FIELD(arg0, u8 *, 0x34) = 0U;
        } else {
            M2C_FIELD(arg0, f32 *, 0x20) = temp_f1 + 1.0f;
        }
    } else if (M2C_FIELD(arg0, u8 *, 0x35) != 0) {
        if (M2C_FIELD(arg0, u8 *, 0x3C) != 0) {
            func_003622A8(M2C_FIELD(arg0, s32 *, 0x40), 1);
            M2C_FIELD(arg0, u8 *, 0x3C) = 0U;
        }
        temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x20);
        if (temp_f0_2 <= 2.0f) {
            M2C_FIELD(arg0, f32 *, 0x20) = 0.0f;
        } else {
            M2C_FIELD(arg0, f32 *, 0x20) = temp_f0_2 - 2.0f;
        }
    }
    if ((M2C_FIELD(arg0, u8 *, 0x34) ^ 1) & (M2C_FIELD(arg0, u8 *, 0x35) ^ 1)) {
        if (M2C_FIELD(arg0, u8 *, 0x3C) != 0) {
            func_003622A8(M2C_FIELD(arg0, s32 *, 0x40), 1);
            M2C_FIELD(arg0, u8 *, 0x3C) = 0U;
        }
        if (M2C_FIELD(arg0, f32 *, 0x24) >= 8.0f && M2C_FIELD(arg0, u8 *, 0x3D) == 0) {
            key = D_006E40E0;
            func_00362178(&key);
            M2C_FIELD(arg0, u8 *, 0x3D) = 1U;
        }
        if (M2C_FIELD(arg0, f32 *, 0x14) <= M2C_FIELD(arg0, f32 *, 0x24)) {
            M2C_FIELD(arg0, f32 *, 0x24) = 0.0f;
        } else {
            M2C_FIELD(arg0, f32 *, 0x24) = (f32) (M2C_FIELD(arg0, f32 *, 0x24) + 1.0f);
        }
    }
    var_f0_2 = M2C_FIELD(arg0, f32 *, 0x18);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x28);
    if (var_f0_2 <= temp_f1_2) {
        temp_t7 = M2C_FIELD(arg0, s32 *, 0x30);
        if (temp_t7 > 0) {
            M2C_FIELD(arg0, f32 *, 0x28) = 0.0f;
            M2C_FIELD(arg0, s32 *, 0x30) = (s32) (temp_t7 - 1);
        } else {
            goto block_25;
        }
    } else {
        var_f0_2 = temp_f1_2 + 1.0f;
block_25:
        M2C_FIELD(arg0, f32 *, 0x28) = var_f0_2;
    }
    if (M2C_FIELD(arg0, f32 *, 0x1C) <= M2C_FIELD(arg0, f32 *, 0x2C)) {
        M2C_FIELD(arg0, f32 *, 0x2C) = 0.0f;
    } else {
        M2C_FIELD(arg0, f32 *, 0x2C) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C) + 1.0f);
    }
}
