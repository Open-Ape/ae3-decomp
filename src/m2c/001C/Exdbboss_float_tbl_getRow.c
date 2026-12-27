#include "common.h"
#include "m2c_macros.h"

/* Returns the row with a number, or 0 if no file was loaded; used by the boss code that looks up health limits,
 * distances, cell borders and camera settings. */
s32 Exdbboss_float_tbl_getRow(void **arg0, s32 arg1) {
    s32 var_v0;
    void *temp_a0;

    temp_a0 = *arg0;
    var_v0 = 0;
    if (temp_a0 != NULL) {
        var_v0 = M2C_FIELD(temp_a0, s32 *, 4) + (arg1 * 0x50);
    }
    return var_v0;
}
