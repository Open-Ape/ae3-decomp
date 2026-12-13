#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B944(s32);                         /* extern */
M2C_UNK func_0026CF50(f32);                         /* extern */

void func_004DB5F0(void *arg0) {
    s32 temp_t7;
    void **temp_t7_2;
    void *var_s0;

    var_s0 = arg0;
    if (M2C_FIELD(arg0, u8 *, 0xE8) != 0) {
        func_0026CF50(0.3f);
    }
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0x4C);
    if (temp_t7 != 0) {
        func_0020B944(temp_t7);
    }
    temp_t7_2 = M2C_FIELD(var_s0, void ***, 0x50);
    if (temp_t7_2 != NULL) {
        M2C_FIELD(*temp_t7_2, void (**)(void **), 4)(temp_t7_2);
    }
}
