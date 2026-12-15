#include "common.h"

/* ease curve: quadratic in up to 0.3, then quadratic out to 1 */
f32 func_003317FC(f32 t) {
    if (t < 0.3f) {
        f32 x = t * 3.333333f;
        return x * x * 0.3f;
    } else {
        f32 x = (t - 0.3f) * 1.4285714f;
        return (x + x - x * x) * 0.7f + 0.3f;
    }
}
