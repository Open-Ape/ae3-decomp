#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020C0F8(f32, f32, f32, f32);
f32 func_00344DC4(void *);
f32 func_0036DA14(f32);
M2C_UNK func_003452F8(void *, s128, M2C_UNK *, f32, f32); /* extern */
extern void *D_00697154;
extern M2C_UNK func_0057F64C;

s32 func_0058E848(void *arg0) {
    f32 temp_f20;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    temp_f20 = func_00344DC4(temp_s1);
    if ((M2C_FIELD(arg0, u8 *, 0x16A) == 0) && (temp_f20 >= 53.0f)) {
        func_003452F8(temp_s1, M2C_FIELD(arg0, s128 *, 0xC0), &func_0057F64C, 10.0f, 0.4f);
        M2C_FIELD(arg0, u8 *, 0x16A) = 1U;
    }
    if ((temp_f20 >= 48.0f) && (temp_f20 <= 62.0f)) {
        M2C_FIELD(arg0, f32 *, 0x16C) = (f32) (func_0036DA14(((temp_f20 - 48.0f) / 14.0f) * 6.2831855f) * 6.0f);
    } else {
        M2C_FIELD(arg0, f32 *, 0x16C) = 0.0f;
    }
    if ((temp_f20 > 57.0f) && (M2C_FIELD(arg0, u8 *, 0x168) == 0)) {
        func_0020C0F8(0.7f, -1.0f, 0.25f, 0.0f);
        M2C_FIELD(arg0, u8 *, 0x168) = 1U;
    }
    M2C_FIELD(D_00697154, f32 *, 0xC0) = 6.0f;
    M2C_FIELD(D_00697154, s128 *, 0xB0) = 0;
    M2C_FIELD(D_00697154, s128 *, 0xA0) = 0;
    return 0;
}
