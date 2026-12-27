#include "common.h"

/* Provisional layout. The callee copies a name through the pointer at +0x48. */
typedef struct Res { u8 pad0[0x48]; void *name; } Res;
typedef struct Obj {
    void *vt;
    void *owner;
    s32 f8;
    s32 fC;
    void *sub;
    Res *a;
    Res *b;
    Res *c;
} Obj;

extern s32 monkey_TriggerProcess_vtable;
void TriggerWatch_construct(void *);
void TriggerWatch_setName(void **, void *);

/* Prepares the behaviour of a monkey that waits for a trigger, whose name comes from the first of its three path
 * sequences that exists. */
void monkey_TriggerProcess_construct(Obj *p, void *owner, Res *a, Res *b, Res *c)
{
    Res *r;
    void **sub;
    /* matching device: keep the incoming object in a0 through the last header store */
    register Obj *self asm("$4") = p;

    p->f8 = 0;
    /* matching device: keep the owner and object live across the initial clear */
    __asm__("" : "+r"(owner), "+r"(self) : "m"(p->f8), "r"(p));
    self->vt = &monkey_TriggerProcess_vtable;
    self->owner = owner;
    /* matching device: order the saved registers around the vtable store */
    __asm__("" : "+r"(c) : "m"(self->vt));
    self->fC = 0;
    sub = &self->sub;
    TriggerWatch_construct(sub);

    p->a = a;
    p->b = b;
    p->c = c;
    /* matching device: finish the field stores before selecting the fallback */
    __asm__("" : "+r"(b) : "r"(c) : "memory");
    r = a ? a : (b ? b : c);
    /* matching device: delay the register restores until the selection is complete */
    __asm__ volatile("" : "+r"(r) : "r"(a));
    TriggerWatch_setName(sub, r->name);
}
