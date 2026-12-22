#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00105378();                   /* extern */
void func_00108A08(f32);                         /* extern */
M2C_UNK func_00208470();                     /* extern */
M2C_UNK func_0020AF68();                   /* extern */

void func_0046C9A0(M2C_UNK *arg0) {
    M2C_UNK *var_s0;
    void **temp_a0;

    var_s0 = arg0;
    temp_a0 = M2C_FIELD(arg0, void ***, 0xC0);
    if (!(M2C_FIELD(*temp_a0, s32 (**)(void **), 0xC)(temp_a0) & 0xFF)) {
        func_00105378((u8 *)var_s0 + 0x60);
        func_00208470(1);
        func_00108A08(0.0f);
        func_0020AF68(var_s0);
    }
}
