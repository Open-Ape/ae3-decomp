#include "common.h"
#include "m2c_macros.h"

s32 func_00350988();                                /* extern */
s32 func_0036F508(M2C_UNK *, M2C_UNK, M2C_UNK);     /* extern */
f32 func_0036F548(M2C_UNK *, f32, f32);             /* extern */
extern M2C_UNK D_00698E48;
extern M2C_UNK D_00713040;

void func_005B0CB8(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x58) = (f32) ((func_0036F508(&D_00698E48, 0, 2) * 2) - 1);
    M2C_FIELD(arg0, f32 *, 0x60) = func_0036F548(&D_00698E48, 50.0f, 80.0f);
    M2C_FIELD(arg0, f32 *, 0x64) = func_0036F548(&D_00698E48, 1.0f, 20.0f);
    M2C_FIELD(arg0, f32 *, 0x5C) = func_0036F548(&D_00698E48, -0.5235987f, 0.5235987f);
    M2C_FIELD(arg0, f32 *, 0x54) = func_0036F548(&D_00698E48, -1.0471973f, 1.0471973f);
    if (func_00350988() == 4) {
        M2C_FIELD(arg0, M2C_UNK **, 0xC0) = &D_00713040;
    }
}
