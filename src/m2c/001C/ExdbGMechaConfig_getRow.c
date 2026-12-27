#include "common.h"
#include "m2c_macros.h"

/* Row of the table of damage values of gadgets by unchecked number, 0 if nothing is loaded; only used while the names
 * are indexed. */
s32 ExdbGMechaConfig_getRow(void **arg0, s32 arg1) {
    s32 var_v0;
    void *temp_a0;

    temp_a0 = *arg0;
    var_v0 = 0;
    if (temp_a0 != NULL) {
        var_v0 = M2C_FIELD(temp_a0, s32 *, 4) + (arg1 * 0x30);
    }
    return var_v0;
}
