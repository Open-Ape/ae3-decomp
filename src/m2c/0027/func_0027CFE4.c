#include "common.h"
#include "m2c_macros.h"

void **func_0027CCFC(void *, s32);                             /* extern */

s128 func_0027CFE4(void *owner, s32 id) {
    void **temp_v0;

    temp_v0 = func_0027CCFC(owner, id);
    return M2C_FIELD(*temp_v0, s128 (**)(void **), 0xC)(temp_v0);
}
