#include "common.h"
#include "m2c_macros.h"

s32 func_0051C854(void *, void *);                             /* extern */

s32 func_0028022C(void *arg0, void *arg1) {
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = func_0051C854(M2C_FIELD(arg0, s32 *, 0x24), arg1);
    if (temp_v0 != 0) {
        func_002801EC(arg0, temp_v0);
        var_v0 = 1;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
