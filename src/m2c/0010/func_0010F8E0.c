#include "common.h"
#include "m2c_macros.h"

extern void *D_006302D0;

void func_0010F8E0(s128 arg0, f32 fparg0) {
    M2C_FIELD(D_006302D0, s128 *, 0xD0) = arg0;
    M2C_FIELD(D_006302D0, f32 *, 0xE4) = fparg0;
}
