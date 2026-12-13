#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002767F4(s32);
s32 func_00276B68(s32, void *, s32, s32, f32);
M2C_UNK func_002773D4(void *, M2C_UNK, M2C_UNK);    /* extern */
extern s128 D_006BDF60;

void func_0046AABC(void *arg0, void *arg1) {
    void **temp_t6;
    void **temp_v0;

    temp_t6 = M2C_FIELD(arg1, void ***, 0xC);
    temp_v0 = M2C_FIELD(*temp_t6, void **(**)(void **, s128), 8)(temp_t6, D_006BDF60);
    if (M2C_FIELD(*temp_v0, s32 (**)(void **), 0x28)(temp_v0) & 0xFF) {
        if (func_00276B68((s32) arg1, arg0 + 0x10, 1, 0, 0.0f) != 0) {
            func_002767F4((s32) arg1);
        }
        func_002773D4(arg1, 0, 0);
    }
}
