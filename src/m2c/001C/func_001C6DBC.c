#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001C6BD8();             /* extern */
s32 func_002BA170();                                /* extern */
M2C_UNK func_002BB03C();                    /* extern */
M2C_UNK func_002BB0A8();                         /* extern */
s32 func_002BB0D0();                                /* extern */
void func_0036D498(void *);                  /* extern */
void *func_0041B800();
extern M2C_UNK D_006D8230;

typedef struct Alloc { s32 (**vt)(struct Alloc *, s32, void *); } Alloc;
typedef struct Obj { struct Obj **owner; s32 buf; s32 count; s32 pad; s32 sub; Alloc *alloc; } Obj;
void func_001C6DBC(Obj **arg0, s32 arg1, s32 arg2) {
    Obj *o;
    Alloc *a;
    Obj *o2;

    *arg0 = NULL;
    if (arg1 != 0) {
        func_002BB03C(arg1, arg2);
        o = (Obj *)func_0041B800(0x18);
        a = (Alloc *)func_002BA170();
        func_0036D498(&o->sub);
        o->alloc = a;
        o->owner = arg0;
        *arg0 = o;
        o->count = func_002BB0D0();
        o2 = *arg0;
        o2->buf = o2->alloc->vt[0](o2->alloc, o2->count * 0x60, &D_006D8230);
        func_001C6BD8(*arg0, arg1);
        func_001C6B6C(*arg0);
        func_002BB0A8(arg1);
    }
}
