#include "common.h"
#include "m2c_macros.h"

void func_0023C898(void *arg0, f32 fparg0) {
    if (M2C_FIELD(arg0, f32 *, 0x30) != fparg0) {
        M2C_FIELD(arg0, f32 *, 0x30) = fparg0;
        M2C_FIELD(arg0, s32 *, 0) = 0;
        M2C_FIELD(arg0, s32 *, 4) = 0;
        M2C_FIELD(arg0, s32 *, 8) = 0;
    }
}
