#include "common.h"
#include "m2c_macros.h"

s32 func_0017E2F0(void *arg0) {
    void **temp_a0;

    temp_a0 = M2C_FIELD(arg0, void ***, 0x30);
    M2C_FIELD(*temp_a0, void (**)(void **), 8)(temp_a0);
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    return 1;
}
