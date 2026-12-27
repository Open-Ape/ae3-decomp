#include "common.h"
#include "m2c_macros.h"

extern void *D_0063F8E4;

/* Color of the shadow around letters, 0 as long as the colors are not loaded. */
s64 fontColors_getShadow(void) {
    s64 var_v0;

    var_v0 = 0;
    if (D_0063F8E4 != NULL) {
        var_v0 = M2C_FIELD(D_0063F8E4, s64 *, 0x18);
    }
    return var_v0;
}
