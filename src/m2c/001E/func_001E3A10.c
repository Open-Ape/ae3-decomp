#include "common.h"
#include "m2c_macros.h"

void func_001E3A10(void *arg0, f32 fparg0, f32 fparg1) {
#ifdef VERSION_SCPS_15096
    M2C_FIELD(arg0, f32 *, 0x44) = (f32) (M2C_FIELD(arg0, f32 *, 0x44) + fparg0);
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) (M2C_FIELD(arg0, f32 *, 0x48) + fparg1);
#else
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) + fparg0);
    M2C_FIELD(arg0, f32 *, 0x44) = (f32) (M2C_FIELD(arg0, f32 *, 0x44) + fparg1);
#endif
}
