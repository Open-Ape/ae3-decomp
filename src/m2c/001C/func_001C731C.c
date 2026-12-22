#include "common.h"
#include "m2c_macros.h"

s32 func_001C7414();                 /* extern */
s32 func_002BB0D0();                                /* extern */
M2C_UNK func_0036D610();            /* extern */

typedef struct Alloc { s32 (**vt)(struct Alloc *, s32, void *); } Alloc;
typedef struct Obj { struct Obj **owner; s32 buf; s32 count; s32 pad; s32 sub; Alloc *alloc; } Obj;
void func_001C731C(Obj *o) {
    s32 n;
    s32 i;
    s32 v;

    n = func_002BB0D0();
    for (i = 0; i < n; i++) {
        v = func_001C7414(o->owner, i);
        func_0036D610(&o->sub, v, v);
    }
}
