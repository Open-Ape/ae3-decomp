#include "common.h"
#include "m2c_macros.h"

s32 ExdbSeDesc_getRow();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s32 exdb_getRowCount();
M2C_UNK NameMap_add();

/* Puts each row of the table of sound effects into the name map, so that it can be found; called at the end of loading. */
void ExdbSeDesc_addRowNames(s32 *arg0) {
    s32 i;
    s32 n;

    n = exdb_getRowCount();
    for (i = 0; i < n; i++) {
        s32 v = ExdbSeDesc_getRow(*arg0, i);
        NameMap_add((u8 *)arg0 + 0x10, v, v);
    }
}
