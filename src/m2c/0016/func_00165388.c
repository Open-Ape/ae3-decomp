#include "common.h"
#include "m2c_macros.h"

extern s32 **D_0063D570;

void func_00165388(u16 *arg0, s32 arg1, f32 unused) {
    if (func_001651E4(arg0) != 0) {
        M2C_FIELD(func_00164C7C(D_0063D570, *arg0), s32 *, 0x128) = arg1;
    }
}
