#include "common.h"
#include "m2c_macros.h"

extern void *D_00697214;

s32 func_00339208(s32 arg0) {
    s32 temp_t7;
    s32 var_v0;

    var_v0 = 0;
    if (D_00697214 != NULL) {
        temp_t7 = M2C_FIELD(D_00697214, s32 *, 0x80);
        if (temp_t7 != 0) {
            var_v0 = temp_t7 == arg0;
        }
    }
    return var_v0;
}
