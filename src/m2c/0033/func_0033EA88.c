#include "common.h"
#include "m2c_macros.h"

f32 *func_005AC960(s32);                            /* extern */
extern void **D_00697CF0;
extern s128 D_00710DB0;

s32 func_0033EA88(void *arg0) {
    f32 *temp_v0_2;
    s32 temp_v0;
    s32 var_t7;
    s32 var_t7_2;
    s32 var_v0;

    var_t7 = 1;
    if (M2C_FIELD(arg0, f32 *, 0x834) != 0.0f) {
        var_t7 = 0;
    }
    var_v0 = 0;
    if (var_t7 & 0xFF) {
        temp_v0 = M2C_FIELD(*D_00697CF0, s32 (**)(void **, s128), 8)(D_00697CF0, D_00710DB0);
        if ((temp_v0 != 0) && (temp_v0_2 = func_005AC960(temp_v0), var_t7_2 = 1, (temp_v0_2 != NULL))) {
            if (!(*temp_v0_2 < 0.9f)) {
                var_t7_2 = 0;
            }
            var_v0 = var_t7_2 & 0xFF;
        } else {
            var_v0 = 0;
        }
    }
    return var_v0;
}
