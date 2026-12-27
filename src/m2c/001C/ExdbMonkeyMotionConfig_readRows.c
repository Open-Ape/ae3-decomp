#include "common.h"
#include "m2c_macros.h"

M2C_UNK ExdbMonkeyMotionConfig_readRow(void *, s32, s32);
s32 exdb_getRowCount();
s32 exdb_getRow(s32);

/* Reads all rows of the opened file into the table of monkey motions and returns how many there are; called while the
 * table is loaded. */
s32 ExdbMonkeyMotionConfig_readRows(void *arg0) {
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_v0;
    s32 var_s1;

    temp_v0 = exdb_getRowCount();
    var_s1 = 0;
    if (temp_v0 > 0) {
        do {
            temp_a2 = exdb_getRow(var_s1);
            temp_a1 = M2C_FIELD(arg0, s32 *, 4) + (var_s1 * 0x290);
            var_s1 += 1;
            ExdbMonkeyMotionConfig_readRow(arg0, temp_a1, temp_a2);
        } while (var_s1 < temp_v0);
    }
    return temp_v0;
}
