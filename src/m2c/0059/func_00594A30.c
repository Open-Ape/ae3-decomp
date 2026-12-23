#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } Pair;

void *func_0031AF8C(void *, void *, s32, f32);
void func_00323938();
s32 func_00343800();
void *func_00344DA0(void *);
void func_00345520(void *, f32);
void func_00346498(void *, f32);
void func_00349B2C();
void func_00349B70(void *, M2C_UNK *, f32);
s32 func_00350FA8();
s32 func_00351218();
extern f32 D_00635484;
extern M2C_UNK D_0070D170;
extern M2C_UNK D_0070D260;
extern const Pair D_0070D3A0;
extern M2C_UNK D_0070D3A8;

s32 func_00594A30(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    void *temp_s0;
    void *temp_s1;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x48C) = 0x1040;
    temp_s1 = temp_s0 + 0x3D0;
    M2C_FIELD(temp_s0, s32 *, 0x840) = 0x20;
    func_00345520(temp_s0, -234.0f);
    func_00350FA8(sp, &D_0070D170);
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s0), sp, 5, 0.3f), void **, 0x140), s32 *, 0x40) = 1;
    func_00349B2C(temp_s1, &D_0070D260);
    func_00349B70(temp_s1, &D_0070D3A8, 0.5f);
    func_00323938(M2C_FIELD(temp_s0, s32 *, 4), 0);
    if (func_00343800(temp_s0) != 0) {
        func_00346498(temp_s0, 30.0f);
    }
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) (D_00635484 * 8.499998f * 0.016666666f);
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (D_00635484 * 50.499996f * 0.016666666f);
    M2C_FIELD(arg0, s32 *, 0x30) = (s32) D_0070D3A0.a;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) D_0070D3A0.b;
    return func_00351218(arg0);
}
