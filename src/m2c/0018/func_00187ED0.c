#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */

f32 func_00187ED0(f32 fparg0, f32 fparg1, f32 fparg2) {
    f32 temp_f1;
    f32 var_f0;
    f32 var_f13;

    var_f13 = fparg1;
    temp_f1 = var_f13 - fparg0;
    if (!(fabsf(temp_f1) < fparg2)) {
        if (temp_f1 < 0.0f) {
            var_f0 = fparg0 - fparg2;
        } else {
            var_f0 = fparg0 + fparg2;
        }
        var_f13 = var_f0;
    }
    return var_f13;
}
