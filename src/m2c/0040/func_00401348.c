#include "common.h"

s32 func_004013B0();              /* static */
s32 func_00401438();                        /* static */
extern s32 D_0074E440;

s32 func_00401348(s32 arg0) {
    s32 *var_s1;
    s32 var_s0;

    var_s0 = arg0;
    if (arg0 >= 0) {
        var_s1 = (s32 *)((u8 *)&D_0074E440 + (arg0 << 7));
        if (*var_s1 == 2) {
            func_004013B0(arg0, 1);
            func_00401438(var_s0);
            *var_s1 = 1;
        }
    }
    return 0;
}
