#include "common.h"

s32 func_00256444();                                /* extern */
s32 func_00256490(s32, s32, s32);                   /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

s32 func_002564AC(s32 arg0, s32 arg1, s32 arg2) {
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
