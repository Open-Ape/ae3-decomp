#include "common.h"
#include "m2c_macros.h"
void *func_0031AF8C(void *, void *, M2C_UNK, f32);
void func_00326CF0();
void *func_00344DA0(void *);
s32 func_00345520(void *, f32);
s32 func_00350FA8();
s32 func_00351218();
extern s32 D_0070A208[];
extern s32 D_0070A210;

s32 func_005837B8(void *arg0) {
    u8 sp[0x30];
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x48C) = 0x1040;
    M2C_FIELD(temp_s0, s32 *, 0x840) = 7;
    M2C_FIELD(temp_s0, s8 *, 0x850) = 1;
    func_00345520(temp_s0, -156.0f);
    func_00326CF0(M2C_FIELD(arg0, s32 *, 0x2C));
    func_00350FA8(sp, &D_0070A210);
    func_0031AF8C(func_00344DA0(temp_s0), sp, 0, 1.0f);
    {
        s32 a = D_0070A208[0];
        s32 c = D_0070A208[1];
        M2C_FIELD(arg0, s32 *, 0x30) = a;
        M2C_FIELD(arg0, s32 *, 0x34) = c;
    }
    return func_00351218(arg0);
}
