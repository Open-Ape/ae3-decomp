#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0030FFD0(void *, s32);
s32 func_003161B8(void *, s32, u8, u8);
M2C_UNK func_00317DFC(void *, void *);
M2C_UNK func_00566304(void *, void *, s128, M2C_UNK, f32);
void **_Znwj(M2C_UNK);                              /* extern */

s32 func_00566F1C(void *arg0, s32 arg1) {
    s32 var_v0;
    void **temp_t7;
    void **temp_v0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 4);
    if (M2C_FIELD(arg0, void ***, 0x14) == NULL) {
        func_00317DFC(temp_s1, arg0 + 0x30);
        temp_v0 = _Znwj(0x90);
        func_00566304(temp_v0, temp_s1, M2C_FIELD(arg0, s128 *, 0x30), 1, 0.0f);
        temp_t7 = M2C_FIELD(arg0, void ***, 0x14);
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        M2C_FIELD(arg0, void ***, 0x14) = temp_v0;
    }
    if (func_003161B8(arg0 + 0x14, arg1, 0U, 0U) != 0) {
        func_0030FFD0(temp_s1, 0);
        var_v0 = 2;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
