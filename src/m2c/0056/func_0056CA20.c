#include "common.h"

/* Provisional owner and resource fields follow the flag and level tests. */
typedef struct Ref { u8 pad0[0xC]; s32 flags; u8 pad10[0x34]; s32 level; } Ref;
typedef struct Obj {
    void *vt;
    Ref *owner;
    const char *name;
    s32 fC;
    s32 f10;
    Ref *a;
    Ref *b;
} Obj;

extern s32 D_006B1300;
extern char D_00707470[];
extern char D_007074A8[];
extern char D_007074F0[];
extern char D_00707528[];
void func_00310658(void *, s32);

void func_0056CA20(Obj *p, Ref *owner, Ref *a, Ref *b)
{
    void *table = &D_006B1300;

    p->name = 0;
    /* matching device: keep the owner live across the first clear and the frame save */
    __asm__("" : "+r"(owner) : "m"(p->name) : "memory");
    p->fC = 0;
    /* matching device: store the vtable after clearing the second word */
    __asm__("" : "+r"(table) : "m"(p->fC));
    p->vt = table;
    p->owner = owner;
    p->f10 = 0;
    p->a = a;
    p->b = b;
    if (a == 0) {
        p->name = D_00707470;
    } else if (a->level == 0) {
        p->name = D_007074A8;
    } else if (b == 0) {
        p->name = D_007074F0;
    } else if (b->level < 3) {
        p->name = D_00707528;
    }
    if (owner->flags & 0x20) {
        func_00310658(owner, 1);
    }
}
