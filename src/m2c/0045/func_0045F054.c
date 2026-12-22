#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001043E8(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_0010CD14(void *);                      /* extern */

void func_0045F054(void *arg0) {
    s32 temp_t7;
    u32 var_s1;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = 0;
    do {
        temp_t7 = M2C_FIELD(var_s0, s32 *, 0x138);
        if (temp_t7 != 0) {
            func_001043E8(temp_t7, 2, 1);
            M2C_FIELD(var_s0, s32 *, 0x138) = 0;
        }
        var_s1 += 1;
        var_s0 += 4;
    } while (var_s1 < 6U);
    func_0010CD14(arg0 + 0xEF0);
}
