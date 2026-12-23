#include "common.h"
#include "m2c_macros.h"
s32 func_0033CBF0();
void *func_00344DA0();
s32 func_00345520(s32, f32);
s32 func_00351218();
extern s32 D_0070E900[];

s32 func_0059AFD4(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x20);
    func_00344DA0(temp_s0);
    func_0033CBF0(temp_s0, 6);
    func_00345520(temp_s0, -156.0f);
    {
        s32 a = D_0070E900[0];
        s32 b = D_0070E900[1];
        M2C_FIELD(arg0, s32 *, 0x2C) = a;
        M2C_FIELD(arg0, s32 *, 0x30) = b;
    }
    return func_00351218(arg0);
}
