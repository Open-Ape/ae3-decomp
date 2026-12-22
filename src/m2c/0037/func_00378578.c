#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003781E8();                      /* extern */

void *func_00378578(void *arg0, void **arg1) {
    s128 temp_t7_2;
    void *temp_t7;
    void *var_s0;

    temp_t7 = M2C_FIELD(*arg1, void **, 0x14);
    var_s0 = arg0;
    if (M2C_FIELD(temp_t7, u8 *, 0xA) == 0) {
        func_003781E8(arg0, temp_t7);
    } else {
        temp_t7_2 = (s128)0;
        M2C_FIELD(arg0, s128 *, 0) = temp_t7_2;
        M2C_FIELD(arg0, s128 *, 0x10) = temp_t7_2;
    }
    return var_s0;
}
