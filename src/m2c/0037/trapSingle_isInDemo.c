#include "common.h"
#include "m2c_macros.h"

extern void **D_006999BC;

/* Says whether a cutscene started by the stage is running; range cameras ask it before they take over the view. */
u8 trapSingle_isInDemo(void) {
    u8 var_v0;

    var_v0 = 0;
    if (D_006999BC != NULL) {
        var_v0 = M2C_FIELD(D_006999BC, u8 *, 0x8A0);
    }
    return var_v0;
}
