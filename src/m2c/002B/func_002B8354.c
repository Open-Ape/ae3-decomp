#include "common.h"
#include "m2c_macros.h"

extern s32 D_0064991C;

void func_002B8354(void *arg0, f32 fparg0, f32 fparg1) {
    M2C_FIELD(arg0, f32 *, 0x84) = fparg0;
    M2C_FIELD(arg0, s8 *, 0x8C) = 1;
    M2C_FIELD(arg0, f32 *, 0x88) = fparg1;
    if ((D_0064991C != 0) && (fparg0 >= 0.4f)) {
        M2C_FIELD(arg0, f32 *, 0x84) = 0.4f;
    }
}
