#include "common.h"
#include "m2c_macros.h"

s32 *func_006223A0(s32, u32);                       /* extern */
u32 func_006223B0(s32);                             /* extern */
extern u32 D_0069E628;

s32 func_006226D0(void **arg0) {
    s32 temp_s1;
    s32 var_s2;
    u32 temp_s0;

    var_s2 = 0;
    temp_s0 = D_0069E628;
    temp_s1 = M2C_FIELD(*arg0, s32 *, 4);
    if (temp_s0 < func_006223B0(temp_s1)) {
        var_s2 = *func_006223A0(temp_s1, temp_s0) != 0;
    }
    return var_s2;
}
