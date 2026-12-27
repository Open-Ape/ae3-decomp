#include "common.h"

f32 fastAtan(f32);

/* Calculates the angle of a direction in radians from its two parts, here usually z and x for the yaw. */
f32 playerCamera_angleOf(f32 fparg0, f32 fparg1) {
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
