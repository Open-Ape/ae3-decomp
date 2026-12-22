#include "common.h"
#include "m2c_macros.h"

extern s128 D_007121F0;

void func_0034A658(void *arg0, s32 arg1, s32 arg2) {
    void **temp_a0;
    void **temp_v0;

    temp_a0 = M2C_FIELD(arg0, void ***, 4);
    temp_v0 = M2C_FIELD(*temp_a0, void **(**)(void **, s128), 8)(temp_a0, D_007121F0);
    if (temp_v0 != NULL) {
        M2C_FIELD(*temp_v0, void (**)(void **, s32, s32), 8)(temp_v0, arg1, arg2);
    }
}
