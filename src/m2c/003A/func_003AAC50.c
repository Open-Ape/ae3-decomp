#include "common.h"
#include "m2c_macros.h"

u32 func_003AAC50(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x24) << 8) >> 8;
}
