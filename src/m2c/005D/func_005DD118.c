#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635488;

void func_005DD118(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(arg0, f32 *, 0x114) + D_00635488);
}
