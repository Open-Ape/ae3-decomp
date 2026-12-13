#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void **func_00221644(void);                             /* extern */
extern s128 D_0070F350;
extern s128 D_0070F360;
extern s128 D_0070F370;

s32 func_00338C68(s32 arg0, s128 arg1) {
    s128 temp_s0;
    s32 var_v0;
    void **temp_v0;

    var_v0 = arg0 + 0x60;
    if (m2c_ee_eq128(arg1, D_0070F350) == 0) {
        temp_s0 = D_0070F360;
        if (m2c_ee_eq128(arg1, temp_s0) != 0) {
            temp_v0 = func_00221644();
            var_v0 = M2C_FIELD(*temp_v0, s32 (**)(void **, s128), 8)(temp_v0, temp_s0);
        } else {
            var_v0 = (m2c_ee_ne128(arg1, D_0070F370) == 0) ? (arg0 + 0x434) : 0;
        }
    }
    return var_v0;
}
