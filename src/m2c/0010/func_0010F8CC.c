#include "common.h"
#include "m2c_macros.h"

extern void *D_006302D0;

void func_0010F8CC(s128 arg0, f32 fparg0) {
    M2C_FIELD(D_006302D0, s128 *, 0xC0) = arg0;
    M2C_FIELD(D_006302D0, f32 *, 0xE0) = fparg0;
}
