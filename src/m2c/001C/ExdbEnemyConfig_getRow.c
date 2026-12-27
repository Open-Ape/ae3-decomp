#include "common.h"
#include "m2c_macros.h"

/* Row of the table of enemy damage settings by unchecked number, 0 if nothing is loaded; for enemies without a row of
 * their own. */
s32 ExdbEnemyConfig_getRow(void **arg0, s32 arg1) {
    s32 var_v0;
    void *temp_a0;

    temp_a0 = *arg0;
    var_v0 = 0;
    if (temp_a0 != NULL) {
        var_v0 = M2C_FIELD(temp_a0, s32 *, 4) + (arg1 * 0x70);
    }
    return var_v0;
}
