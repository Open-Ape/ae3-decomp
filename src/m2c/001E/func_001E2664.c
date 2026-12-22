#include "common.h"
#include "m2c_macros.h"

unsigned long func_003B11D0(s32, s32, s32, s32, f32);

void func_001E2664(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 scale) {
#ifdef VERSION_SCPS_15096
    M2C_FIELD(arg0, s64 *, 0x30) = func_003B11D0(arg1, arg2, arg3, arg4, scale);
#else
    M2C_FIELD(arg0, s32 *, 0x2C) = (s32) func_003B11D0(arg1, arg2, arg3, arg4, scale);
#endif
}
