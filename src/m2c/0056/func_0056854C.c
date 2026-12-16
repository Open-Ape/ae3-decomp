#include "common.h"
#include "m2c_macros.h"

int func_0032D214();
extern s128 D_00706E80;

s32 func_0056854C(void *arg0) {
    s32 var_t7;
    void **temp_v0;
    void *temp_v0_2;

    temp_v0 = (void **)func_0032D214();
    if (temp_v0 == NULL) {
        return 0;
    }
    temp_v0_2 = M2C_FIELD(*temp_v0, void *(**)(void **, s128), 8)(temp_v0, D_00706E80);
    var_t7 = 0;
    if ((temp_v0_2 != NULL) && !(M2C_FIELD(temp_v0_2, f32 *, 4) <= 0.0f)) {
        var_t7 = M2C_FIELD(M2C_FIELD(temp_v0_2, void **, 0), s32 (**)(void *, s128), 4)(temp_v0_2, M2C_FIELD(arg0, s128 *, 0x30)) & 0xFF;
    }
    return var_t7;
}
