#include "common.h"
#include "m2c_macros.h"

s32 exdb_getRowCount(void);
void *ExdbBulletParam_getRow(void *, s32);
void NameMap_add(void *, void *, void *);

/* Enters every row of the settings of bullets into the name map, so that it can be found by name; called once the rows
 * are read. */
void ExdbBulletParam_addRowNames(void **arg0) {
    s32 i;
    s32 n;
    void *v;

    n = exdb_getRowCount();
    for (i = 0; i < n; i++) {
        v = ExdbBulletParam_getRow(*arg0, i);
        NameMap_add((u8 *)arg0 + 16, v, v);
    }
}
