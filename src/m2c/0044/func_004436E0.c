#include "common.h"
#include "m2c_macros.h"

s32 func_0010B1FC();                                /* extern */
M2C_UNK func_0020B3F4();                 /* extern */
void func_00443804();                     /* static */
void func_00443960();                     /* static */
s32 func_00443998();                      /* static */

void func_004436E0(void *arg0) {
    f32 temp_f0;
    s32 var_s1;
    void *var_s0;

    if (func_0010B1FC() == 0) {
        goto block_2;
    }
    goto block_6;
block_2:
    var_s0 = arg0 + 0x188;
    var_s1 = 0;
loop_4:
    func_0020B3F4(var_s0, 0);
    var_s1 += 1;
    var_s0 += 8;
    if (var_s1 < 0x10) {
        goto loop_4;
    }
    return;
block_6:
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x248) + M2C_FIELD(arg0, f32 *, 0x120);
    M2C_FIELD(arg0, f32 *, 0x248) = temp_f0;
    if (!(M2C_FIELD(arg0, f32 *, 0x258) <= temp_f0)) {
        goto block_8;
    }
    func_00443998(arg0);
    M2C_FIELD(arg0, f32 *, 0x248) = 0.0f;
block_8:
    func_00443960(arg0);
    func_00443804(arg0);
    return;
}
