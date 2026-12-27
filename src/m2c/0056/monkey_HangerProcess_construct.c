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

extern s32 monkey_HangerProcess_vtable;
extern char D_00707470[];
extern char D_007074A8[];
extern char D_007074F0[];
extern char D_00707528[];
void monkeyBody_setRadarPointBehind(void *, s32);

/* Prepares a monkey that hangs from an object; notes a message if its settings are missing or too short, and then the
 * monkey does nothing. */
void monkey_HangerProcess_construct(Obj *p, Ref *owner, Ref *a, Ref *b)
{
    void *table = &monkey_HangerProcess_vtable;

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
        monkeyBody_setRadarPointBehind(owner, 1);
    }
}
