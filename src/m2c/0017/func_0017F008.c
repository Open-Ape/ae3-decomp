#include "common.h"
#include "m2c_macros.h"

s32 func_0017F008(void *arg0) {
    void **temp_a0;

    temp_a0 = M2C_FIELD(arg0, void ***, 0x14);
    M2C_FIELD(*temp_a0, void (**)(void **), 4)(temp_a0);
    return 0;
}
