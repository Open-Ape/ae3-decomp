#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

void func_0038C5F8(void *arg0, f32 fparg0, f32 fparg1) {
    M2C_FIELD(arg0, f32 *, 0x4C) = fparg1;
    if (fparg1 == 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x50) = fparg0;
        M2C_FIELD(arg0, f32 *, 0x54) = fparg0;
    }
    M2C_FIELD(arg0, f32 *, 0x54) = fparg0;
}
