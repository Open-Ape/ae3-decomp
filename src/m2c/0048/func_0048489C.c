#include "common.h"
#include "m2c_macros.h"

f32 fabsf(f32);

M2C_UNK func_001043E8(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_00104470(void *, M2C_UNK);             /* extern */
f32 func_001044B8(void *, M2C_UNK);                 /* extern */
M2C_UNK func_0010CD14(void *);                      /* extern */
M2C_UNK func_0010CD9C(void *);                      /* extern */
M2C_UNK func_0010F1B0(s32, M2C_UNK *);              /* extern */
extern M2C_UNK D_006C11C8;

void func_0048489C(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    s32 var_t6;

    var_t6 = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (var_t6) {                               /* irregular */
    case 0:
        M2C_FIELD(arg0, s8 *, 0x7B) = 0;
        func_0010CD14(arg0 + 0x16C0);
        func_00104470(arg0, 1);
        return;
    case 2:
        temp_f4 = M2C_FIELD(arg0, f32 *, 0x140);
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x160);
        temp_f3 = M2C_FIELD(arg0, f32 *, 0x120);
        M2C_FIELD(arg0, f32 *, 0x140) = (f32) (temp_f4 + (-temp_f4 * temp_f3));
        M2C_FIELD(arg0, f32 *, 0x160) = (f32) (temp_f2 + (-temp_f2 * temp_f3));
        if (func_001044B8(arg0, 0) > 1.5f) {
            func_001043E8(arg0, 4, 1);
            return;
        }
        return;
    case 1:
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x140);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x160);
        M2C_FIELD(arg0, s8 *, 0x1E8) = 0;
        temp_f4_2 = M2C_FIELD(arg0, f32 *, 0x120);
        temp_f0_2 = (temp_f0 + (-temp_f0 * temp_f4_2)) * 0.95f;
        temp_f1_2 = (temp_f1 + (-temp_f1 * temp_f4_2)) * 0.95f;
        M2C_FIELD(arg0, f32 *, 0x140) = temp_f0_2;
        M2C_FIELD(arg0, f32 *, 0x160) = temp_f1_2;
        if (fabsf(temp_f0_2 + temp_f1_2) < 30.0f) {
            func_0010F1B0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006C11C8);
            func_0010CD9C(arg0 + 0x230);
            func_0010CD9C(arg0 + 0x310);
            func_0010CD9C(arg0 + 0x3F0);
            func_0010CD9C(arg0 + 0x4D0);
            /* Duplicate return node #12. Try simplifying control flow for better match */
            func_00104470(arg0, 1);
            return;
        }
        break;
    }
}
