#include "common.h"
#include "m2c_macros.h"

void **func_0027CCFC(void *, s32);

void func_0027D0FC(void *owner, s32 id) {
    void **temp_v0;

    temp_v0 = func_0027CCFC(owner, id);
    M2C_FIELD(*temp_v0, M2C_UNK (**)(void **), 0x1C)(temp_v0);
}
