#include "common.h"

f32 fastAtan(f32);

/* Computes the horizontal angle in radians from positive Z toward positive X when comparing a target direction with
 * the search direction. */
f32 playerAttack_angleOfZX(f32 fparg0, f32 fparg1) {
    f32 *var_t7;
    f32 var_f1;
    f32 var_f20;
    f32 var_f21;
    f32 var_f22;

    var_f22 = 0.0f;
    var_f20 = fparg0;
    var_f21 = fparg1;
    if (fparg0 == 0.0f) {
        var_f1 = -1.57079632679f;
        if (!(fparg1 < 0.0f)) {
            var_f1 = 1.57079632679f;
        }
    } else {
        var_f1 = fastAtan(fparg1 / fparg0);
        if (var_f20 < 0.0f) {
            var_f1 += (var_f21 < 0.0f) ? -3.14159265359f : 3.14159265359f;
        }
    }
    return var_f1;
}
