#include "common.h"
#include "m2c_macros.h"
void *func_0031AF8C(void *, void *, M2C_UNK, f32);
void *func_00344DA0(void *);
s32 func_00345520(void *, f32);
s32 func_00349C1C();
s32 func_00350FA8();
s32 func_00351218();
extern s32 D_0070E5B8[];
extern s32 D_0070E5C0;
extern s32 D_0070E5D0;

s32 func_00599114(void *arg0) {
    u8 sp[0x30];
    void *temp_a0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    func_00345520(temp_s1, -156.0f);
    func_00350FA8(sp, &D_0070E5C0);
    func_0031AF8C(func_00344DA0(temp_s1), sp, 6, 1.0f);
    temp_a0 = M2C_FIELD(arg0, void **, 0x20);
    func_00349C1C(temp_a0 + 0x3D0, &D_0070E5D0, M2C_FIELD(temp_a0, s128 *, 0x6C0), 0);
    {
        s32 a = D_0070E5B8[0];
        s32 c = D_0070E5B8[1];
        M2C_FIELD(arg0, s32 *, 0x2c) = a;
        M2C_FIELD(arg0, s32 *, 0x30) = c;
    }
    return func_00351218(arg0);
}
