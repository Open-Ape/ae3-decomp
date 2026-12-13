#include "common.h"
#include "m2c_macros.h"
void *func_0031AF8C(void *, void *, s32, f32);
s32 func_003439A0();
void *func_00344DA0(void *);
void func_00349B2C();
s32 func_00350FA8();
extern s32 D_0070F790;
extern s32 D_0070F810;

s32 func_005A1F00(void *arg0)
{
    u8 sp[0x30];
    s32 var_v0;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    if (M2C_FIELD(arg0, u8 *, 0x40) == 0) {
        var_v0 = 0;
        if (M2C_FIELD(arg0, s32 *, 0x74) <= 0) {
            if (func_003439A0(temp_s0, 8) != 0) {
                M2C_FIELD(arg0, u8 *, 0x40) = 1U;
                func_00349B2C(temp_s0 + 0x3D0, &D_0070F810);
                func_00350FA8(sp, &D_0070F790);
                M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s0), sp, 0xC, 1.0f), void **, 0x140),
                          s32 *, 0x40) = 1;
                var_v0 = 1;
                M2C_FIELD(arg0, s32 *, 0xB8) = 5;
            } else {
                goto block_5;
            }
        }
    } else {
    block_5:
        var_v0 = 0;
    }
    return var_v0;
}
