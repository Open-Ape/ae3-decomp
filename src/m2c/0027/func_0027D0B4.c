#include "common.h"
#include "m2c_macros.h"

void **func_0027CCFC(void *, s32);

u8 func_0027D0B4(void *owner, s32 id) {
    return M2C_FIELD(func_0027CCFC(owner, id), u8 *, 0x40);
}
