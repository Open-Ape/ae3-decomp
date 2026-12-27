#include "common.h"
#include "m2c_macros.h"

/* Returns the row with a number, or 0 if no file was loaded; used by Yellow, his enemy manager and the weapon of Janet
 * when they are created. */
s32 Exdbb_YellowParam_getRow(void **arg0, s32 arg1) {
    s32 var_v0;
    void *temp_a0;

    temp_a0 = *arg0;
    var_v0 = 0;
    if (temp_a0 != NULL) {
        var_v0 = M2C_FIELD(temp_a0, s32 *, 4) + (arg1 * 0xA0);
    }
    return var_v0;
}
