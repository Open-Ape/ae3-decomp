#include "common.h"
#include "m2c_macros.h"

/* Number of rows in the table of whole-number boss settings, 0 if nothing is loaded; called when the dragon lets rocks
 * fall. */
s32 Exdbboss_int_tbl_getRowCount(void **arg0) {
    s32 var_v0;
    void *temp_a0;

    temp_a0 = *arg0;
    var_v0 = 0;
    if (temp_a0 != NULL) {
        var_v0 = M2C_FIELD(temp_a0, s32 *, 8);
    }
    return var_v0;
}
