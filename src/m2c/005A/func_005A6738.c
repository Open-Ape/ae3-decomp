#include "common.h"
#include "m2c_macros.h"

void func_0031AD24(void *);
void *func_0031AF8C(void *, void *, s32, f32);
M2C_UNK *func_0034367C();
void *func_00344DA0(void *);
void func_00345570(void *, f32);
void func_003466E4();
int func_00350988();
s32 func_00350F10(void *, const void *);
s32 func_00351218();
extern f32 D_00635484;
typedef struct { s32 a, b; } Pair;
extern const Pair D_007100D0;
extern M2C_UNK D_007100D8;
extern M2C_UNK D_007100E8;

s32 func_005A6738(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x840) = 7;
    M2C_FIELD(temp_s0, s32 *, 0x48C) = (s32) (M2C_FIELD(temp_s0, s32 *, 0x48C) | 0x1000);
    func_0031AD24((sp + 0x20));
    if (func_00350F10(sp, func_0034367C(temp_s0, &D_007100D8, -1)) == 0) {
        func_00350F10(sp, &D_007100E8);
    }
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s0), sp, 1, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
    func_00345570(temp_s0, 0.2f);
    if (func_00350988() == 0) {
        func_003466E4(temp_s0, 0, 1);
    }
    M2C_FIELD(arg0, Pair *, 0x2C) = D_007100D0;
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (D_00635484 * 8.499998f * 0.016666666f);
    return func_00351218(arg0);
}
