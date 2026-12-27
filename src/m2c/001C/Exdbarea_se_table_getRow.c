#include "common.h"
#include "m2c_macros.h"

/* Row of the table of area sounds by unchecked number, 0 if nothing is loaded; used for indexing and when the sound
 * system makes an object for each row. */
s32 Exdbarea_se_table_getRow(void **arg0, s32 arg1) {
    s32 var_v0;
    void *temp_a0;

    temp_a0 = *arg0;
    var_v0 = 0;
    if (temp_a0 != NULL) {
        var_v0 = M2C_FIELD(temp_a0, s32 *, 4) + (arg1 * 0x30);
    }
    return var_v0;
}
