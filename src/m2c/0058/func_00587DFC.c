#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } Pair;

void func_00168838(f32, f32);
void func_00168AD8(f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
void func_0033E2AC();
void *func_00344DA0(void *);
void func_00345520(void *, f32);
void func_003482C0(void *, void *, M2C_UNK, M2C_UNK *, f32);
void func_00349BDC();
int func_00350970();
s32 func_00350FA8();
s32 func_00351218();
extern M2C_UNK D_0070AAC0;
extern const Pair D_0070ACB8;
extern M2C_UNK D_0070ACC0;
extern M2C_UNK D_0070ACD0;

s32 func_00587DFC(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    void *temp_s0;
    void *temp_s2;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x48C) = 0x1060;
    M2C_FIELD(temp_s0, s32 *, 0x8B8) = 0;
    temp_s2 = temp_s0 + 0x3D0;
    M2C_FIELD(temp_s0, s32 *, 0x840) = 0x27;
    func_00345520(temp_s0, -234.0f);
    func_0033E2AC(temp_s0, 4);
    M2C_FIELD(arg0, _Bool *, 0x40) = 1;
    func_00350FA8(sp, &D_0070ACC0);
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s0), sp, 0, 2.0f), void **, 0x140), s32 *, 0x40) = 1;
    func_003482C0(temp_s2, arg0 + 0x42, (func_00350970() == 0) ? 3 : 8, &D_0070AAC0, 1.0f);
    func_00349BDC(temp_s2, &D_0070ACD0, 0);
    func_00168838(1.0f, 0.3f);
    func_00168AD8(0.6f, 0.3f);
    M2C_FIELD(arg0, Pair *, 0x30) = D_0070ACB8;
    return func_00351218(arg0);
}
