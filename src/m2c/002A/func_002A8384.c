#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038C44C(void *, f32, f32, f32);    /* extern */

void func_002A8384(void *arg0, s32 arg1) {
    void *temp_t7;

    M2C_FIELD(arg0, s32 *, 0x1F0) = arg1;
    temp_t7 = (void *)((u32)(arg1 << 3) + (u32)arg0);
    func_0038C44C(M2C_FIELD(arg0, M2C_UNK **, 0x208), M2C_FIELD(temp_t7, f32 *, 0x60), M2C_FIELD(temp_t7, f32 *, 0x64), 0.0f);
}
