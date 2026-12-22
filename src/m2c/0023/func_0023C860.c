#include "common.h"
#include "m2c_macros.h"

void func_0023C860(s16 *arg0, s32 arg1, f32 fparg0) {
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD((u8 *)arg0 + (arg1 * 4), f32 *, 0x20) = fparg0;
}
