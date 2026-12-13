#include "common.h"
#include "m2c_macros.h"

void **func_0037D348();                             /* extern */
extern s128 D_00710E20;

void *func_005AC960(void *arg0) {
    f32 var_f20;
    void **temp_v0;
    void *var_v0;

    var_f20 = 0.0f;
    if (func_0037D348() != NULL) {
        temp_v0 = func_0037D348();
        var_f20 = *M2C_FIELD(*temp_v0, f32 *(**)(void **, s128), 8)(temp_v0, D_00710E20);
    }
    var_v0 = NULL;
    if (!((var_f20 - M2C_FIELD(arg0, f32 *, 0x94)) < 0.5f) && !((var_f20 - M2C_FIELD(arg0, f32 *, 0x98)) > 0.1f) && (M2C_FIELD(arg0, u8 *, 0x91) != 0)) {
        var_v0 = (M2C_FIELD(arg0, u8 *, 0x90) == 0) ? arg0 : NULL;
    }
    return var_v0;
}
