#include "common.h"
#include "m2c_macros.h"

extern void **D_006999BC;

u8 func_0037D360(void) {
    u8 var_v0;

    var_v0 = 0;
    if (D_006999BC != NULL) {
        var_v0 = M2C_FIELD(D_006999BC, u8 *, 0x8A0);
    }
    return var_v0;
}
