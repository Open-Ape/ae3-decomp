#include "common.h"
#include "m2c_macros.h"

/* Number of rows in the table of shock waves, 0 if the file was missing. */
s32 ExdbShockWaveParam_getRowCount(void **arg0) {
    s32 var_v0;
    void *temp_a0;

    temp_a0 = *arg0;
    var_v0 = 0;
    if (temp_a0 != NULL) {
        var_v0 = M2C_FIELD(temp_a0, s32 *, 8);
    }
    return var_v0;
}
