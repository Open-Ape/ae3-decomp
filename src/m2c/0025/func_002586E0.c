#include "common.h"
#include "m2c_macros.h"

void func_002586E0(s32 arg0, s32 arg1, f32 fparg0) {
    M2C_FIELD(((arg1 * 4) + arg0), f32 *, 0x190) = fparg0;
}
