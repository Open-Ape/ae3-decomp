#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635488;

void func_00356D18(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) (M2C_FIELD(arg0, f32 *, 0x70) + D_00635488);
}
