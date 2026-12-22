#include "common.h"
#include "m2c_macros.h"

s32 *func_004FDB9C(void *, void *);                            /* extern */

s32 func_0023F5EC(s32 *arg0, void *arg1) {
    s32 *temp_v0;
    s32 var_t7;

    temp_v0 = func_004FDB9C(*arg0, arg1);
    var_t7 = -1;
    if (temp_v0 != NULL) {
        var_t7 = *temp_v0;
    }
    return var_t7;
}
