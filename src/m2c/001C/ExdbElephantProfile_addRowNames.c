#include "common.h"
#include "m2c_macros.h"

s32 ExdbElephantProfile_getRow();
s32 exdb_getRowCount();
M2C_UNK NameMap_add();

/* Puts each row of the table of elephant profiles into the name map, so that it can be found by its name; called once
 * the rows are read. */
void ExdbElephantProfile_addRowNames(u8 *arg0) {
    s32 i;
    s32 n;
    s32 v;

    n = exdb_getRowCount();
    for (i = 0; i < n; i++) {
        v = ExdbElephantProfile_getRow(*(s32 *)arg0, i);
        NameMap_add(arg0 + 0x10, v, v);
    }
}
