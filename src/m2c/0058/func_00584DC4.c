#include "common.h"
#include "m2c_macros.h"

s32 func_0036F508(M2C_UNK *, M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_0058515C(s32);                         /* extern */
extern M2C_UNK D_00698E48;

s32 func_00584DC4(void *arg0, s32 arg1, s32 arg2, void *arg3) {
    if ((M2C_FIELD(arg3, f32 *, 0x20) >= 5.0f) && (func_0036F508(&D_00698E48, 0, 0x64) >= 0x3D)) {
        func_0058515C(M2C_FIELD(arg0, s32 *, 0x38));
    }
    return 0;
}
