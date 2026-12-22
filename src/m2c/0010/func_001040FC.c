#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00104170();                            /* extern */
M2C_UNK func_002782D0(s32);                         /* extern */

void func_001040FC(void *arg0) {
    s32 temp_t7;
    void *var_s0;

    var_s0 = arg0;
    M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(arg0, s128 *, 0xF0);
    func_00104170(arg0);
    M2C_FIELD(M2C_FIELD(var_s0, void **, 0), void (**)(void *), 0x38)(var_s0);
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0xE0);
    if (temp_t7 != 0) {
        func_002782D0(temp_t7);
        return;
    }
    if (M2C_FIELD(var_s0, s32 *, 0xDC) == 0) {
        M2C_FIELD(M2C_FIELD(var_s0, void **, 0), void (**)(void *), 0x30)(var_s0);
    }
}
