#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } Pair;

void func_0031AE0C(void *, f32, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
void func_00344798();
void *func_00344DA0(void *);
void func_00345520(void *, f32);
s32 func_00350F54();
s32 func_00351218();
extern f32 D_00635484;
extern M2C_UNK D_00710C30;
extern const Pair D_00710D38;

s32 func_005AC1F0(void *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x48C) = 0x1060;
    M2C_FIELD(temp_s0, s32 *, 0x840) = 0x13;
    func_00344798(temp_s0);
    M2C_FIELD(temp_s0, s32 *, 0x844) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x468) = (s32) (D_00635484 * 0.116667f);
    func_00345520(temp_s0, -312.0f);
    func_0031AE0C((sp + 0x30), 1.0f, 1.0f, 31.0f);
    func_00350F54(sp, &D_00710C30, (sp + 0x30));
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s0), sp, 4, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
    M2C_FIELD(arg0, Pair *, 0x2C) = D_00710D38;
    return func_00351218(arg0);
}
