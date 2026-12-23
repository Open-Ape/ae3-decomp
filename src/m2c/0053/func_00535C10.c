#include "common.h"
#include "m2c_macros.h"
void func_002B43A0();
void func_002B44C4();
M2C_UNK func_002B4558();
void func_002B49C8(void *, M2C_UNK *, f32);
void func_002B5588();
/* Name constructor with explicit destination storage. */
void Octaword_fromText(void *, const void *);
s32 func_005355A4();
void func_00535E1C();
extern M2C_UNK D_006F2BB0;
extern M2C_UNK D_006F2BB8;
extern M2C_UNK D_006F2BE0;
extern M2C_UNK D_006F2DD8;
extern M2C_UNK D_006F2DE8;
extern M2C_UNK D_006F2DF8;
extern M2C_UNK D_006F2E00;

void func_00535C10(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 sp[0x20] __attribute__((aligned(16)));
    s32 var_s4;
    void *temp_s0;
    void *temp_s1;
    void *temp_s2;
    void *temp_s3;

    if (M2C_FIELD(arg0, u8 *, 0xB0) == 0) {
        {
            s32 value = 0;
            M2C_FIELD(arg0, s32 *, 0xB4) = value;
        }
        var_s4 = 0;
        do {
            temp_s2 = arg0 + (var_s4 * 0x50);
            var_s4 += 1;
            if (M2C_FIELD(temp_s2, u8 *, 0x10) == 0) {
                M2C_FIELD(temp_s2, s32 *, 0x14) = 0;
                M2C_FIELD(temp_s2, s32 *, 0x1C) = -1;
                M2C_FIELD(temp_s2, s32 *, 0x20) = -1;
                M2C_FIELD(temp_s2, s32 *, 0x18) = arg1;
                Octaword_fromText(sp, NULL);
                M2C_FIELD(temp_s2, _Bool *, 0x10) = 1;
                M2C_FIELD(temp_s2, s128 *, 0x30) = M2C_FIELD(sp, s128 *, 0x0);
                /* matching device: copy the two lanes through one register. */
                __asm__ volatile("");
                M2C_FIELD(temp_s2, s128 *, 0x40) = M2C_FIELD(sp, s128 *, 0x10);
            }
        } while (var_s4 < 2);
        temp_s1 = arg0 + 0xB8;
        temp_s3 = arg0 + 0x118;
        temp_s0 = arg0 + 0x178;
        func_005355A4(arg0 + (M2C_FIELD(arg0, s32 *, 0xB4) * 0x50) + 0x10, 0);
        func_002B43A0(temp_s1, arg2, &D_006F2DD8, arg3);
        func_002B43A0(temp_s3, arg2, &D_006F2DE8, arg3);
        func_002B43A0(temp_s0, arg2, &D_006F2DF8, arg3);
        M2C_FIELD(arg0, s32 *, 0xD8) = 1;
        func_002B5588(temp_s1);
        M2C_FIELD(arg0, s32 *, 0x138) = 1;
        M2C_FIELD(arg0, s64 *, 0x168) = (s64) (M2C_FIELD(arg0, s64 *, 0x168) | 0xD);
        func_002B5588(temp_s3);
        M2C_FIELD(arg0, s64 *, 0x1C8) = (s64) (M2C_FIELD(arg0, s64 *, 0x1C8) | 6);
        func_002B4558(temp_s0, &D_006F2BB8);
        func_002B44C4(temp_s0, &D_006F2BE0);
        func_002B5588(temp_s0);
        M2C_FIELD(arg0, _Bool *, 0x19D) = 0;
        M2C_FIELD(arg0, s32 *, 0x198) = 1;
        func_002B49C8(temp_s0, &D_006F2BB0, 1.0f);
        func_002B49C8(temp_s0, &D_006F2E00, 1.0f);
        func_002B49C8(temp_s0, &D_006F2BB8, 0.0f);
        M2C_FIELD(arg0, _Bool *, 0x1D8) = 1;
        M2C_FIELD(arg0, s32 *, 0x1DC) = 0x80808080;
        func_00535E1C(arg0, 0);
        M2C_FIELD(arg0, _Bool *, 0xB0) = 1U;
    }
}
