#include "common.h"
#include "m2c_macros.h"

s32 exdb_getRowCount(void);
void *ExdbMissileParam_getRow(void *, s32);
void NameMap_add(void *, void *, void *);

/* Enters all rows of the table of missiles into its map by name, so that they can be found. */
void ExdbMissileParam_addRowNames(void **arg0) {
    s32 i;
    s32 n;
    void *v;

    n = exdb_getRowCount();
    for (i = 0; i < n; i++) {
        v = ExdbMissileParam_getRow(*arg0, i);
        NameMap_add((u8 *)arg0 + 16, v, v);
    }
}
