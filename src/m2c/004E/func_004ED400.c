#include "common.h"
#include "m2c_macros.h"

s32 *func_00101584();                            /* extern */
s32 *func_0044E280();                            /* extern */

void func_004ED400(void *arg0, s32 arg1) {
    s32 *var_v0;
    s32 var_s1;
    s32 var_s2;
    void *var_s0;

    M2C_FIELD(arg0, s32 **, 0) = NULL;
    var_s0 = arg0;
    M2C_FIELD(arg0, s32 **, 4) = NULL;
    var_s1 = arg1;
    M2C_FIELD(var_s0, void **, 8) = NULL;
    if (arg1 != 0) {
        var_s2 = arg1 * 0x10;
        var_v0 = func_00101584(var_s2);
        if (var_v0 == NULL) {
            var_v0 = func_0044E280(var_s2);
        }
    } else {
        var_v0 = NULL;
    }
    M2C_FIELD(var_s0, s32 **, 0) = var_v0;
    M2C_FIELD(var_s0, s32 **, 4) = var_v0;
    M2C_FIELD(var_s0, void **, 8) = (void *) ((s128 *)var_v0 + var_s1);
}
