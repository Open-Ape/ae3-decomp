#include "common.h"
#include "m2c_macros.h"

void func_0031AD24(void *);
void *func_0031AF8C(void *, void *, s32, f32);
M2C_UNK *func_0034367C();
void *func_00344DA0(void *);
s32 func_00350F10(void *, const void *);
s32 func_00351218();
extern f32 D_00635484;
typedef struct { s32 a, b; } Pair;
extern const Pair D_00710140;
extern M2C_UNK D_00710148;

s32 func_005A6B58(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s1, s32 *, 0x840) = 0xE;
    M2C_FIELD(temp_s1, _Bool *, 0x850) = 0;
    func_0031AD24((sp + 0x20));
    if (func_00350F10(sp, func_0034367C(temp_s1, &D_00710148, 0)) == 0) {
        func_00350F10(sp, func_0034367C(temp_s1, &D_00710148, 1));
    }
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s1), sp, 5, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
    M2C_FIELD(arg0, Pair *, 0x2C) = D_00710140;
    M2C_FIELD(arg0, s32 *, 0x44) = (s32) (D_00635484 * 23.499998f * 0.016666666f);
    return func_00351218(arg0);
}
