#include "common.h"

f32 func_0036DEC8(f32);                             /* extern */
extern f32 D_0071CA88;
extern f32 D_0071CA8C;

f32 func_00383384(f32 fparg0, f32 fparg1) {
    f32 *var_t7;
    f32 var_f1;
    f32 var_f22;

    var_f22 = 0.0f;
    if (fparg0 == 0.0f) {
        var_f1 = -1.5707964f;
        if (!(fparg1 < 0.0f)) {
            var_f1 = 1.5707964f;
        }
    } else {
        var_f1 = func_0036DEC8(fparg1 / fparg0);
        if (fparg0 < 0.0f) {
            if (fparg1 < 0.0f) {
                var_t7 = &D_0071CA88;
            } else {
                var_t7 = &D_0071CA8C;
            }
            var_f1 += *var_t7;
        }
    }
    return var_f1;
}
