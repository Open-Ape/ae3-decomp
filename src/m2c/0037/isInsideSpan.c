#include "common.h"

/* Whether a value lies between start and start plus length; used with the time of one frame to notice that a moment
 * has passed. */
s32 isInsideSpan(f32 fparg0, f32 fparg1, f32 fparg2) {
    s32 var_v0;

    var_v0 = 1;
    if (!(((fparg0 - fparg1) * (fparg0 - (fparg1 + fparg2))) < 0.0f)) {
        var_v0 = 0;
    }
    return var_v0;
}
