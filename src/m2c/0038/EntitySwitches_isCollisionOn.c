#include "common.h"
#include "m2c_macros.h"

/* True if the object is solid, as last told by the messages col_on and col_off. */
u8 EntitySwitches_isCollisionOn(void **arg0) {
    u8 var_v0;
    void *temp_a0;

    temp_a0 = *arg0;
    var_v0 = 0;
    if (M2C_FIELD(temp_a0, u8 *, 7) != 0) {
        var_v0 = M2C_FIELD(temp_a0, u8 *, 5);
    }
    return var_v0;
}
