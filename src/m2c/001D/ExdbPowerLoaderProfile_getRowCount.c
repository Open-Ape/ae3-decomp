#include "common.h"
#include "m2c_macros.h"

/* Number of rows in the table with the profiles of the power loader enemy, 0 if nothing is loaded; no caller in the
 * game. */
s32 ExdbPowerLoaderProfile_getRowCount(void **arg0) {
    s32 var_v0;
    void *temp_a0;

    temp_a0 = *arg0;
    var_v0 = 0;
    if (temp_a0 != NULL) {
        var_v0 = M2C_FIELD(temp_a0, s32 *, 8);
    }
    return var_v0;
}
