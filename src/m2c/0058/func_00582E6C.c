#include "common.h"
#include "m2c_macros.h"
void *func_0031AF8C(void *, void *, M2C_UNK, f32);
void *func_00344DA0(void *);
void func_00345520(void *, f32);
s32 func_00343800(void *);
void func_00346498(void *, f32);
s32 func_00350FA8();
s32 func_00351218();
extern const s32 D_0070A0F8[];
typedef struct { s32 a, b; } Pair;

s32 func_00582E6C(void *arg0) {
    u8 sp[0x30];
    void *temp_s0;
    s32 on;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x48C) = 0x1040;
    M2C_FIELD(temp_s0, s32 *, 0x840) = 0x20;
    func_00345520(temp_s0, -156.0f);
    on = func_00343800(temp_s0);
    M2C_FIELD(arg0, u8 *, 0x41) = on;
    if (on) {
        func_00346498(temp_s0, 30.0f);
    }
    func_00350FA8(sp, M2C_FIELD(arg0, s32 *, 0x38));
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s0), sp, 0, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
    {
        s32 a = D_0070A0F8[0];
        s32 c = D_0070A0F8[1];
        M2C_FIELD(arg0, s32 *, 0x30) = a;
        M2C_FIELD(arg0, s32 *, 0x34) = c;
    }
    return func_00351218(arg0);
}
