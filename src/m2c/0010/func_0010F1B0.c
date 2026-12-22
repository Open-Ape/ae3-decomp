#include "common.h"
#include "m2c_macros.h"

s32 func_0010ECFC();                                /* extern */
s32 func_0010EE38(u8 *, const char *);                     /* extern */
void func_0010EFE0(u8 *, const char *);                            /* extern */
M2C_UNK func_0023C578(s32, s32, s32, s32);          /* extern */
void func_0023C860(s16 *, s32, f32);           /* extern */
void func_0023C87C(s16 *, s32, f32);           /* extern */
s32 func_0023CAA4(s32, M2C_UNK);                    /* extern */
f32 func_0023CAC8(s32, M2C_UNK);                    /* extern */
f32 func_0023CAD8(s32, M2C_UNK);                    /* extern */
extern f32 D_00635484;

void func_0010F1B0(void *arg0, s32 arg1) {
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x1C8) == 0) {
        func_0010EFE0(arg0, (const char *)arg1);
        return;
    }
    temp_s3 = func_0010ECFC(arg0, arg1);
    temp_s0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), s32 *, 0xFC);
    temp_s2 = func_0023CAA4(temp_s0, 0);
    temp_s1 = func_0023CAA4(temp_s0, 1);
    temp_f20 = func_0023CAC8(temp_s0, 0);
    temp_f21 = func_0023CAC8(temp_s0, 1);
    temp_f22 = func_0023CAD8(temp_s0, 1);
    func_0023C578(temp_s0, temp_s2, temp_s1, temp_s3);
    func_0023C87C((s16 *)temp_s0, 0, temp_f20);
    func_0023C87C((s16 *)temp_s0, 1, temp_f21);
    func_0023C87C((s16 *)temp_s0, 2, 0.0f);
    func_0023C860((s16 *)temp_s0, 1, temp_f22);
    func_0023C860((s16 *)temp_s0, 2, 0.0f);
    M2C_FIELD(arg0, s32 *, 0x1C8) = 3;
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) (1.0f / (D_00635484 * M2C_FIELD(arg0, f32 *, 0x114)));
    temp_v0 = func_0010EE38(arg0, (const char *)arg1);
    M2C_FIELD(arg0, s32 *, 0x1DC) = temp_v0;
    M2C_FIELD(arg0, u8 *, 0xF0) = (u8) M2C_FIELD(((temp_v0 * 0x10) + M2C_FIELD(arg0, s32 *, 0x1D4)), u8 *, 0xC);
}
