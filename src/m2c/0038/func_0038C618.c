#include "common.h"
#include "m2c_macros.h"

void func_0038C618(void *arg0, f32 fparg0, f32 fparg1) {
    M2C_FIELD(arg0, f32 *, 0x48) = fparg1;
    if (fparg1 == 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x40) = fparg0;
        M2C_FIELD(arg0, f32 *, 0x44) = fparg0;
    }
    M2C_FIELD(arg0, f32 *, 0x44) = fparg0;
}
