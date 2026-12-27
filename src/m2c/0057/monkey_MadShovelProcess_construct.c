#include "common.h"

/* Provisional layout. The two adjacent words are always copied together. */
typedef struct Pair { s32 a; s32 b; } Pair;
typedef struct Src { u8 pad0[0x4C]; f32 value; } Src;
typedef struct Obj {
    void *vt;
    Src *src;
    Pair range;
    s32 f10;
    s32 f14;
    void *target;
    f32 value;
} Obj;

extern s32 monkey_MadShovelProcess_vtable;
extern const Pair D_007088C8;
extern const Pair D_007088D0;

/* Starts with the snow shoveling if the monkey is mad already, otherwise with its outburst of anger; keeps the marked
 * area and the speed of the motion. */
void monkey_MadShovelProcess_construct(Obj *p, Src *src, void *target, f32 value)
{
    Pair tmp = {0, 0};
    Pair sel;

    p->src = src;
    p->range = tmp;
    p->f10 = 0;
    p->f14 = 0;
    p->target = target;
    p->value = value;
    p->vt = &monkey_MadShovelProcess_vtable;

    /* The two arms exchange the source and copy slots on the stack. */
    if (0.0f < src->value) {
        tmp = D_007088C8;
        p->range.a = tmp.a;
        sel.a = tmp.a;
        p->range.b = tmp.b;
        sel.b = tmp.b;
    } else {
        sel = D_007088D0;
        p->range.a = sel.a;
        tmp.a = sel.a;
        p->range.b = sel.b;
        tmp.b = sel.b;
    }
}
