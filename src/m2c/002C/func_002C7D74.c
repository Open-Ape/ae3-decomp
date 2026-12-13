#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002C773C(void *, s32, f32);
M2C_UNK func_002C6108(void *);                      /* extern */

void func_002C7D74(void *arg0) {
    f32 temp_f0;

    func_002C773C(arg0, 0x03030303, 0.3f);
    func_002C6108(arg0);
    if (M2C_FIELD(arg0, f32 *, 0x234) <= 0.0f) {
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x224) + 0.02f;
        M2C_FIELD(arg0, f32 *, 0x224) = temp_f0;
        if (temp_f0 > 100.0f) {
            M2C_FIELD(arg0, f32 *, 0x224) = 100.0f;
        }
    }
}
