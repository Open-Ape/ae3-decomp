#include "common.h"
#include "m2c_macros.h"

s32 strcmp(void *, s32);                     /* extern */

void *func_0054286C(void *arg0, s32 arg1) {
    void *var_s0;

    var_s0 = M2C_FIELD(arg0, void **, 0x140);
loop_1:
    if (var_s0 != NULL) {
        if (strcmp(var_s0, arg1) != 0) {
            var_s0 = M2C_FIELD(var_s0, void **, 0x74);
            goto loop_1;
        }
    }
    return var_s0;
}
