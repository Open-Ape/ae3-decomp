#include "common.h"

s32 func_00256444(s32 *, const void *);
s32 func_00256490(s32 *, s32, void *);
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);

s32 func_002564AC(s32 *arg0, const void *arg1, void *arg2) {
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = func_00256444(arg0, arg1);
    if (temp_v0 >= 0) {
        var_v0 = func_00256490(arg0, temp_v0, arg2);
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
