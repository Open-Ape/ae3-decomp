#include "common.h"
#include "m2c_macros.h"

s32 func_001B4E6C(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 0x6ED) ^ 1;
}
