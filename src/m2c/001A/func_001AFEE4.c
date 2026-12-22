#include "common.h"
#include "m2c_macros.h"

s32 func_001AFEE4(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x6E4) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0x1A0);
    return 0;
}
