#include "common.h"
#include "m2c_macros.h"

void *func_00239B18(void *, void *, void *, void *);

s32 func_002399E8(void ***arg0, void *arg1, void *arg2, s32 arg3) {
    s32 var_v0;
    void *temp_t7;

    var_v0 = 0;
    temp_t7 = **arg0;
    if (temp_t7 != NULL) {
        var_v0 = (s32) (func_00239B18(temp_t7, arg1, arg2, arg2 + (arg3 * 4)) - arg2) >> 2;
    }
    return var_v0;
}
