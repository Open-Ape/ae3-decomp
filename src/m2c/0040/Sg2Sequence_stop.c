#include "common.h"

s32 Sg2Sequence_pause();
s32 Sg2Sequence_resume();
extern s32 D_0074E440;

/* Stops a playing music sequence and lets its notes fade out. */
s32 Sg2Sequence_stop(s32 arg0) {
    s32 *var_s1;
    s32 var_s0;

    var_s0 = arg0;
    if (arg0 >= 0) {
        var_s1 = (s32 *)((u8 *)&D_0074E440 + (arg0 << 7));
        if (*var_s1 == 2) {
            Sg2Sequence_pause(arg0, 0);
            Sg2Sequence_resume(var_s0);
            *var_s1 = 1;
        }
    }
    return 0;
}
