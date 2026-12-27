#include "common.h"
#include "m2c_macros.h"

/* Address of a row in the table of bullets that can be sent back by its number, 0 if the file was missing; the index
 * is not checked. */
s32 ExdbReturnBulletParam_getRow(void **arg0, s32 arg1) {
    s32 var_v0;
    void *temp_a0;

    temp_a0 = *arg0;
    var_v0 = 0;
    if (temp_a0 != NULL) {
        var_v0 = M2C_FIELD(temp_a0, s32 *, 4) + (arg1 * 0x240);
    }
    return var_v0;
}
