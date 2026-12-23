#include "common.h"
#include "m2c_macros.h"

void _Unwind_SetIP(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x2C8) = arg1;
}
