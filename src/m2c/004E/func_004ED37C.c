#include "common.h"
#include "m2c_macros.h"

void *func_00101584();                           /* extern */
void *func_0044E280();                           /* extern */

void func_004ED37C(void *arg0, s32 arg1, const void *alloc) {
    s32 temp_s0;
    void *var_v0;

    M2C_FIELD(arg0, void **, 0) = NULL;
    M2C_FIELD(arg0, void **, 4) = NULL;
    M2C_FIELD(arg0, void **, 8) = NULL;
    if (arg1 != 0) {
        temp_s0 = arg1 * 0x2C;
        var_v0 = func_00101584(temp_s0);
        if (var_v0 == NULL) {
            var_v0 = func_0044E280(temp_s0);
        }
    } else {
        var_v0 = NULL;
    }
    M2C_FIELD(arg0, void **, 0) = var_v0;
    M2C_FIELD(arg0, void **, 4) = var_v0;
    M2C_FIELD(arg0, void **, 8) = (void *) (var_v0 + (arg1 * 0x2C));
}
