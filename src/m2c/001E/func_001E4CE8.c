#include "common.h"
#include "m2c_macros.h"

void func_001E4CE8(void *arg0, s32 arg1) {
#ifdef VERSION_SCPS_15096
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s32 *, 0xB4) = arg1;
#else
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s32 *, 0xC0) = arg1;
#endif
}
