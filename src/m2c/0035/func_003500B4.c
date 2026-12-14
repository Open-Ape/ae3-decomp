#include "common.h"
#include "m2c_macros.h"

s32 func_003500B4(void *arg0) {
    s32 var_v0;
    void **temp_t7;
    void *temp_t6;

    var_v0 = 0;
    temp_t6 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), void **, 0x40C);
    temp_t7 = *(void ***)((M2C_FIELD(temp_t6, s32 *, 0x1C) * 4) + M2C_FIELD(temp_t6, s32 *, 4));
    if (temp_t7 != NULL) {
        var_v0 = (M2C_FIELD(*temp_t7, s32 (**)(void **), 0x14)(temp_t7) & 0xFF) != 0;
    }
    return var_v0;
}
