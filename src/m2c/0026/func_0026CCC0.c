#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635488;
extern void *D_006496F4;

void func_0026CCC0(void) {
    M2C_FIELD(D_006496F4, s32 *, 0) = 2;
    M2C_FIELD(D_006496F4, f32 *, 0xC) = (f32) (D_00635488 * -2.0f);
}
