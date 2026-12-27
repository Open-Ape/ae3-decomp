#include "common.h"
#include "m2c_macros.h"

s32 ExdbDropItemProfile_getRow();
s32 exdb_getRowCount();
M2C_UNK NameMap_add();

typedef struct Alloc { s32 (**vt)(struct Alloc *, s32, void *); } Alloc;
typedef struct Obj { struct Obj **owner; s32 buf; s32 count; s32 pad; s32 sub; Alloc *alloc; } Obj;
/* Puts each row of the table of item drop chances into the name map, so that it can be found by its name; called once
 * the rows are read. */
void ExdbDropItemProfile_addRowNames(Obj *o) {
    s32 n;
    s32 i;
    s32 v;

    n = exdb_getRowCount();
    for (i = 0; i < n; i++) {
        v = ExdbDropItemProfile_getRow(o->owner, i);
        NameMap_add(&o->sub, v, v);
    }
}
