#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E1D84();                      /* extern */
void func_00289D6C();           /* static */
extern M2C_UNK D_006AF928;

void func_00289820(void *arg0) {
    s32 *var_t6;
    s32 var_t5;
    void *var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006AF928;
    func_001E1D84(arg0 + 0xC);
    var_t6 = var_s0 + 0xF0;
    var_t5 = 0x15;
loop_1:
    *var_t6 = 0;
    var_t5 -= 1;
    var_t6 += 1;
    if (var_t5 != -1) {
        goto loop_1;
    }
    M2C_FIELD(var_s0, s8 *, 0x50) = 0;
#ifndef VERSION_SCPS_15096
    func_00289D6C(var_s0, 1);
#endif
    return;
}
