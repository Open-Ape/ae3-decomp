#include "common.h"
#include "m2c_macros.h"

s32 func_001AFB14(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 0x713) ^ 1;
}
