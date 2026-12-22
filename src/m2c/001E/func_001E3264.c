#include "common.h"
#include "m2c_macros.h"

void func_001E3264(void *arg0) {
#ifdef VERSION_SCPS_15096
    M2C_FIELD(arg0, s32 *, 0x130) = (s32) M2C_FIELD(arg0, s32 *, 0xB8);
#else
    M2C_FIELD(arg0, s32 *, 0x110) = (s32) M2C_FIELD(arg0, s32 *, 0x9C);
#endif
}
