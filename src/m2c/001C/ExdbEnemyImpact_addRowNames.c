#include "common.h"
#include "m2c_macros.h"

s32 exdb_getRowCount(void);
void *ExdbEnemyImpact_getRow(void *, s32);
void NameMap_add(void *, void *, void *);

/* Puts each row of the table of enemy impacts into the name map, so that it can be found by its name; called once the
 * rows are read. */
void ExdbEnemyImpact_addRowNames(void **arg0) {
    s32 i;
    s32 n;
    void *v;

    n = exdb_getRowCount();
    for (i = 0; i < n; i++) {
        v = ExdbEnemyImpact_getRow(*arg0, i);
        NameMap_add((u8 *)arg0 + 16, v, v);
    }
}
