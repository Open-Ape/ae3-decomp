#include "common.h"
#include "m2c_macros.h"

s32 func_003AADA0(void *arg0, s32 arg1) {
    return M2C_FIELD(((arg1 * 0x10) + M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x38)), s32 *, 0xC);
}
