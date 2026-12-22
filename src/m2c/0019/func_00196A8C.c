#include "common.h"
#include "m2c_macros.h"

s32 func_0018A69C();                             /* extern */
M2C_UNK func_0018A6FC();           /* extern */
s32 func_0041B8B0();                             /* extern */

void func_00196A8C(void *arg0, s32 arg1) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_t7;

    temp_v0 = func_0018A69C(arg1);
    M2C_FIELD(arg0, s32 *, 0x874) = temp_v0;
    temp_v0_2 = func_0041B8B0(temp_v0 * 4);
    M2C_FIELD(arg0, s32 *, 0x870) = temp_v0_2;
    M2C_FIELD(arg0, s32 *, 0x86C) = temp_v0_2;
    func_0018A6FC(arg1, temp_v0_2, 1);
    var_t7 = M2C_FIELD(arg0, s32 *, 0x874);
    if (var_t7 > 0) {
        do {
            var_t7 -= 1;
        } while (var_t7 != 0);
    }
}
