#include "common.h"
#include "m2c_macros.h"

s32 exdb_getRowCount(void);
s32 ExdbEnemyProfile_getRow(void *, s32);
void NameMap_add(void *, s32, s32);

/* Puts each row of the table of enemy profiles into the name map, so that it can be found by its name; called once the
 * rows are read. */
void ExdbEnemyProfile_addRowNames(u8 **arg0) {
    s32 n;
    s32 i;
    s32 v;

    n = exdb_getRowCount();
    for (i = 0; i < n; i++) {
        v = ExdbEnemyProfile_getRow(*arg0, i);
        NameMap_add((u8 *)arg0 + 0x10, v, v);
    }
}
