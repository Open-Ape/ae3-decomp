#include "common.h"
#include "m2c_macros.h"

void func_0031AD24();
void *func_0031AF8C(void *, void *, s32, f32);
void func_00332428();
M2C_UNK *func_0034367C();
void *func_00344DA0(void *);
s32 func_00350F10();
s32 func_00350FA8();
s32 func_00351218();
typedef struct { s32 a, b; } Pair;
extern const Pair D_00710160;
extern M2C_UNK D_00710168;
extern M2C_UNK D_00710178;

s32 func_005A6D04(void *arg0) {
    u8 sp[0x60] __attribute__((aligned(16)));
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s1, s32 *, 0x840) = 0xA;
    func_00332428(temp_s1 + 0x2E8, 0);
    M2C_FIELD(temp_s1, s32 *, 0x8B8) = 1;
    func_0031AD24((sp + 0x20));
    if (func_00350F10(sp, func_0034367C(temp_s1, &D_00710168, -1)) != 0) {
        func_0031AF8C(func_00344DA0(temp_s1), sp, 8, 1.0f);
    } else {
        func_00350FA8((sp + 0x30), func_0034367C(temp_s1, &D_00710178, -1));
        func_0031AF8C(func_00344DA0(temp_s1), sp + 0x30, 8, 1.0f);
    }
    M2C_FIELD(arg0, s32 *, 0x2C) = D_00710160.a;
    M2C_FIELD(arg0, s32 *, 0x30) = D_00710160.b;
    return func_00351218(arg0);
}
