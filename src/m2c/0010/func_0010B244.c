#include "common.h"
#include "m2c_macros.h"

M2C_UNK **(***func_0015DCDC(s32, s32))(M2C_UNK);    /* extern */
extern f32 D_00649918;

void func_0010B244(f32 *arg0, void **arg1) {
    M2C_UNK (*var_t7)(void **);
    f32 temp_f20;
    void *temp_t7;

    temp_f20 = D_00649918;
    if (temp_f20 < *arg0) {
        temp_t7 = *arg1;
        if (temp_f20 <= 0.0f) {
            var_t7 = M2C_FIELD(temp_t7, M2C_UNK (**)(void **), 4);
        } else {
            var_t7 = M2C_FIELD(temp_t7, M2C_UNK (**)(void **), 0);
        }
        var_t7(arg1);
    }
    *arg0 = temp_f20;
}
