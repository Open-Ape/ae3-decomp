#include "common.h"
#include "m2c_macros.h"

void func_001E3A2C(void *arg0, f32 fparg0, f32 fparg1) {
#ifdef VERSION_SCPS_15096
    M2C_FIELD(arg0, f32 *, 0x120) = fparg0;
    M2C_FIELD(arg0, f32 *, 0x124) = fparg1;
#else
    M2C_FIELD(arg0, f32 *, 0x100) = fparg0;
    M2C_FIELD(arg0, f32 *, 0x104) = fparg1;
#endif
}
