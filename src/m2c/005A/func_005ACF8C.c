#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } Pair;

void *func_0031AF8C(void *, void *, s32, f32);
void func_00332428();
void *func_00344DA0(void *);
s32 func_00350FA8();
s32 func_00351218();
extern f32 D_00635484;
extern const Pair D_00710EA8;
extern M2C_UNK D_00710EB0;
extern M2C_UNK D_00710EC0;

s32 func_005ACF8C(void *arg0) {
    u8 sp[0x60] __attribute__((aligned(16)));
    void *temp_s1;
    void *temp_v0;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s1, s32 *, 0x840) = 0x1A;
    M2C_FIELD(temp_s1, s32 *, 0x48C) = (s32) (M2C_FIELD(temp_s1, s32 *, 0x48C) | 0x100);
    func_00332428(temp_s1 + 0x2E8, 9);
    M2C_FIELD(arg0, _Bool *, 0x3D) = 0;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x34), s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (D_00635484 * 90.49999f * 0.016666666f);
    M2C_FIELD(arg0, s32 *, 0x44) = (s32) (D_00635484 * 18.499998f * 0.016666666f);
    func_00350FA8(sp, &D_00710EB0);
    func_00350FA8((sp + 0x30), &D_00710EC0);
    temp_v0 = func_0031AF8C(func_00344DA0(temp_s1), sp, 3, 1.0f);
    M2C_FIELD(M2C_FIELD(temp_v0, void **, 0x140), s32 *, 0x40) = 1;
    func_0031AF8C(temp_v0, (sp + 0x30), 0, 1.0f);
    M2C_FIELD(arg0, Pair *, 0x2C) = D_00710EA8;
    return func_00351218(arg0);
}
