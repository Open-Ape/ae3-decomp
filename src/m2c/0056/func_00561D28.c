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
    u8 active;
} Obj;

extern s32 D_006B0FE0;
extern const Pair D_007056B8;
extern const Pair D_007056C0;

void func_00561D28(Obj *p, Src *src, void *target, u8 on)
{
    Pair tmp = {0, 0};
    Pair sel;

    p->src = src;
    p->range = tmp;
    p->f10 = 0;
    p->f14 = 0;
    p->target = target;
    p->active = 0;
    p->vt = &D_006B0FE0;

    /* The two arms exchange the source and copy slots on the stack. */
    if (on) {
        tmp = D_007056B8;
        p->range.a = tmp.a;
        sel.a = tmp.a;
        p->range.b = tmp.b;
        sel.b = tmp.b;
    } else {
        sel = D_007056C0;
        p->range.a = sel.a;
        tmp.a = sel.a;
        p->range.b = sel.b;
        tmp.b = sel.b;
    }
}
