#include "common.h"
#include "m2c_macros.h"

void *func_00239BE4(void *, void *, void *, void *, f32);

s32 func_00239A34(void ***arg0, void *arg1, void *arg2, s32 arg3, f32 fparg0) {
    s32 var_v0;
    void *temp_t7;

    var_v0 = 0;
    temp_t7 = **arg0;
    if (temp_t7 != NULL) {
        var_v0 = (s32) (func_00239BE4(temp_t7, arg1, arg2, arg2 + (arg3 * 4), fparg0) - arg2) >> 2;
    }
    return var_v0;
}
