#include "common.h"
#include "m2c_macros.h"

s32 _Unwind_GetIP(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x2C8);
}
