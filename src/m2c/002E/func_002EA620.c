#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
extern void *D_00693D28;

f32 func_002EA620(void) {
    f32 var_f0;

    var_f0 = 0.0f;
    if (D_00693D28 != NULL) {
        var_f0 = M2C_FIELD(D_00693D28, f32 *, 0x738);
    }
    return var_f0;
}
