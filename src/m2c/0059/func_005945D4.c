#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } Pair;

void *func_0031AF8C(void *, void *, s32, f32);
void *func_00344DA0(void *);
void func_00345570(void *, f32);
void func_003482C0(void *, M2C_UNK, M2C_UNK, M2C_UNK *, f32);
s32 func_00350FA8();
s32 func_00351218();
extern const Pair D_0070D348;
extern M2C_UNK D_0070D350;
extern M2C_UNK D_0070D360;

s32 func_005945D4(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    void *temp_s0;
    void *temp_s2;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    temp_s2 = temp_s0 + 0x3D0;
    M2C_FIELD(temp_s0, s32 *, 0x48C) = (s32) (M2C_FIELD(temp_s0, s32 *, 0x48C) & ~4);
    func_00345570(temp_s0, 0.5f);
    func_00350FA8(sp, &D_0070D350);
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s0), sp, 0xA, 1.3f), void **, 0x140), s32 *, 0x40) = 2;
    func_003482C0(temp_s2, 0, 9, &D_0070D360, 1.0f);
    func_003482C0(temp_s2, 0, 0xA, &D_0070D360, 1.0f);
#ifdef VERSION_SCPS_15096
    M2C_FIELD(arg0, s32 *, 0x70) = 0;
#else
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
#endif
    M2C_FIELD(arg0, Pair *, 0x30) = D_0070D348;
    return func_00351218(arg0);
}
