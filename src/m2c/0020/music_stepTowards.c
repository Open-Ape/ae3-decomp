#include "common.h"

/* Moves a volume towards its target by at most one step; called every frame. */
f32 music_stepTowards(f32 fparg0, f32 fparg1, f32 fparg2) {
    f32 temp_f1;
    f32 var_f0;

    temp_f1 = fparg1 - fparg0;
    var_f0 = fparg1;
    if (fparg2 < temp_f1) {
        return fparg0 + fparg2;
    }
    if (temp_f1 < -fparg2) {
        var_f0 = fparg0 - fparg2;
    }
    return var_f0;
}
