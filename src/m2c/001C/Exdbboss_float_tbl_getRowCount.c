#include "common.h"
#include "m2c_macros.h"

/* Tells how many rows the table for the number lists of the bosses has, 0 if no file was loaded; nothing calls it. */
s32 Exdbboss_float_tbl_getRowCount(void **arg0) {
    s32 var_v0;
    void *temp_a0;

    temp_a0 = *arg0;
    var_v0 = 0;
    if (temp_a0 != NULL) {
        var_v0 = M2C_FIELD(temp_a0, s32 *, 8);
    }
    return var_v0;
}
