#include "common.h"
#include "m2c_macros.h"

s32 func_0052DF74(void *arg0) {
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 0x30);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    return 2;
}
