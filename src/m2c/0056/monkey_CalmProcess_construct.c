#include "common.h"

/* Provisional layout. The two adjacent words are always copied together. */
typedef struct Pair { s32 a; s32 b; } Pair;
typedef struct Src { u8 pad0[0x20]; void **handle; u8 pad24[0x1C]; s32 flag; } Src;
typedef struct Obj {
    void *vt;
    s32 src;
    Pair range;
    void *f10;
    s32 f14;
    s32 target;
} Obj;

extern s32 monkey_CalmProcess_vtable;
extern const Pair D_007055D8;
extern const Pair monkey_CalmProcess_Step_Idle;

s32 senses_isSuspicious(void **);

/* Constructor: starts by looking around if the monkey is on land and already suspicious, otherwise by idling. */
void monkey_CalmProcess_construct(Obj *p, Src *src, s32 target)
{
    Pair tmp = {0, 0};
    Pair sel;

    p->src = (s32)src;
    p->f10 = 0;
    p->range = tmp;
    p->f14 = 0;
    p->target = target;
    p->vt = &monkey_CalmProcess_vtable;
    /* matching device: separate the table write from the state selection. */
    while (0) {}
    /* The two arms exchange the source and copy slots on the stack. */
    if (!src->flag && senses_isSuspicious(src->handle)) {
        /* matching device: load the first state word before the second. */
        s32 x = *(volatile const s32 *)&D_007055D8.a;
        s32 y = D_007055D8.b;
        /* matching device: keep both words of sel together before the first tmp store. */
        *(volatile s32 *)&tmp.a = x;
        tmp.b = y;
        p->range.a = x;
        sel.a = x;
        p->range.b = y;
        sel.b = y;
    } else {
        sel = monkey_CalmProcess_Step_Idle;
        p->range.a = sel.a;
        tmp.a = sel.a;
        p->range.b = sel.b;
        tmp.b = sel.b;
    }
}
