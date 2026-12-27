#include "common.h"
#include "m2c_macros.h"

M2C_UNK ExdbDropItemProfile_readRows();
s32 exdb_getDefaultAllocator();
M2C_UNK exdb_open();
M2C_UNK exdb_close();
s32 exdb_getRowCount();
void NameMap_construct(void *);
void *operator_new();
extern M2C_UNK D_006D8360;

typedef struct Alloc { s32 (**vt)(struct Alloc *, s32, void *); } Alloc;
typedef struct Obj { struct Obj **owner; s32 buf; s32 count; s32 pad; s32 sub; Alloc *alloc; } Obj;
/* Copy of the constructor for derived classes, with the default allocator; reads the table of item drop chances from a
 * file in memory; nobody calls it. */
void ExdbDropItemProfile_construct_base(Obj **arg0, s32 arg1, s32 arg2) {
    Obj *o;
    Alloc *a;
    Obj *o2;

    *arg0 = NULL;
    if (arg1 != 0) {
        exdb_open(arg1, arg2);
        o = (Obj *)operator_new(0x18);
        a = (Alloc *)exdb_getDefaultAllocator();
        NameMap_construct(&o->sub);
        o->alloc = a;
        o->owner = arg0;
        *arg0 = o;
        o->count = exdb_getRowCount();
        o2 = *arg0;
        o2->buf = o2->alloc->vt[0](o2->alloc, o2->count * 0x170, &D_006D8360);
        ExdbDropItemProfile_readRows(*arg0, arg1);
        ExdbDropItemProfile_addRowNames(*arg0);
        exdb_close(arg1);
    }
}
