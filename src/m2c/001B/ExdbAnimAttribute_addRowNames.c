#include "common.h"
#include "m2c_macros.h"

s32 exdb_getRowCount(void);
void *ExdbAnimAttribute_getRow(void *, s32);
void NameMap_add(void *, void *, void *);

/* Puts each row of the table of motion speeds into the name map, so that it can be found; called at the end of loading. */
void ExdbAnimAttribute_addRowNames(void **arg0) {
    s32 i;
    s32 n;
    void *v;

    n = exdb_getRowCount();
    for (i = 0; i < n; i++) {
        v = ExdbAnimAttribute_getRow(*arg0, i);
        NameMap_add((u8 *)arg0 + 16, v, v);
    }
}
