#include "common.h"
#include "m2c_macros.h"

s32 func_003A8330(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x12) == 1;
}
