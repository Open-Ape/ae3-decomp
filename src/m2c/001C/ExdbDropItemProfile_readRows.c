#include "common.h"
#include "m2c_macros.h"

M2C_UNK ExdbDropItemProfile_readRow(void *, s32, s32);
s32 exdb_getRowCount();
s32 exdb_getRow(s32);

/* Reads all rows of the opened exdb file into the table of item drop chances and returns their number; called while
 * the table is loaded. */
s32 ExdbDropItemProfile_readRows(void *arg0) {
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_v0;
    s32 var_s1;

    temp_v0 = exdb_getRowCount();
    var_s1 = 0;
    if (temp_v0 > 0) {
        do {
            temp_a2 = exdb_getRow(var_s1);
            temp_a1 = M2C_FIELD(arg0, s32 *, 4) + (var_s1 * 0x170);
            var_s1 += 1;
            ExdbDropItemProfile_readRow(arg0, temp_a1, temp_a2);
        } while (var_s1 < temp_v0);
    }
    return temp_v0;
}
