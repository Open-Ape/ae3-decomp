#include "common.h"
#include "m2c_macros.h"

/* True if the object is shown, as last told by the messages disp_on and disp_off. */
u8 EntitySwitches_isDisplayOn(void **arg0) {
    u8 var_v0;
    void *temp_a0;

    temp_a0 = *arg0;
    var_v0 = 0;
    if (M2C_FIELD(temp_a0, u8 *, 7) != 0) {
        var_v0 = M2C_FIELD(temp_a0, u8 *, 6);
    }
    return var_v0;
}
