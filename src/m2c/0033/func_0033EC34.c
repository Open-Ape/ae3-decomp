#include "common.h"
#include "m2c_macros.h"

s32 func_003815DC(s32);                             /* extern */
extern void **D_00697CF0;
extern s128 D_00710DD0;

s32 func_0033EC34(void *arg0) {
    s32 temp_v0;
    s32 var_t7;
    s32 var_v0;

    var_t7 = 1;
    if (M2C_FIELD(arg0, f32 *, 0x834) != 0.0f) {
        var_t7 = 0;
    }
    if ((var_t7 & 0xFF) && (temp_v0 = M2C_FIELD(*D_00697CF0, s32 (**)(void **, s128), 8)(D_00697CF0, D_00710DD0), (temp_v0 != 0))) {
        var_v0 = func_003815DC(temp_v0);
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
