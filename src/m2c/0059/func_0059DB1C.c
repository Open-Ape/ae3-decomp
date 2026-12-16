#include "common.h"
#include "m2c_macros.h"

f32 func_0036F548(M2C_UNK *, f32, f32);
extern M2C_UNK D_00698E48;

void func_0059DB1C(void *arg0) {
    f32 bound;

    if (M2C_FIELD(arg0, s8 *, 0x1D0) != 0) {
        bound = 5.0f;
        M2C_FIELD(arg0, f32 *, 0x5C) = func_0036F548(&D_00698E48, -1.2217302f, 1.2217302f);
        M2C_FIELD(arg0, f32 *, 0x64) = func_0036F548(&D_00698E48, -bound, 15.0f);
    } else {
        bound = 20.0f;
        M2C_FIELD(arg0, f32 *, 0x5C) = func_0036F548(&D_00698E48, -0.3490658f, 0.3490658f);
        M2C_FIELD(arg0, f32 *, 0x64) = func_0036F548(&D_00698E48, -13.0f, bound);
    }
    M2C_FIELD(arg0, f32 *, 0x54) = func_0036F548(&D_00698E48, -3.1415923f, 3.1415923f);
}
