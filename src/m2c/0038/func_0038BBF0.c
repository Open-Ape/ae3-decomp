#include "common.h"
#include "m2c_macros.h"

s32 func_003704E8(s32);
s32 func_001E497C(s32);                             /* extern */

s32 func_0038BBF0(u32 arg0, s32 arg1) {
    s32 var_v0;
    void *temp_a1;

    temp_a1 = (void *)(((u32)arg1 << 5) + arg0);
    var_v0 = 0;
    if (M2C_FIELD(temp_a1, u8 *, 0) != 0) {
        var_v0 = func_001E497C(func_003704E8(M2C_FIELD(temp_a1, s32 *, 0xC)));
    }
    return var_v0;
}
