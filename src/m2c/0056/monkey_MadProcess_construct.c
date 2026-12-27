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
} Obj;

extern s32 monkey_MadProcess_vtable;
extern const Pair D_00707AD8;
extern const Pair D_00707AE0;

/* Constructor of the process of a mad monkey: a monkey that is mad already begins with the search, another one first
 * flies into a rage. */
void monkey_MadProcess_construct(Obj *p, Src *src)
{
    Pair tmp = {0, 0};
    Pair sel;

    p->src = src;
    p->range = tmp;
    p->f10 = 0;
    p->f14 = 0;
    p->vt = &monkey_MadProcess_vtable;

    /* The two arms exchange the source and copy slots on the stack. */
    if (0.0f < src->value) {
        tmp = D_00707AD8;
        p->range.a = tmp.a;
        sel.a = tmp.a;
        p->range.b = tmp.b;
        sel.b = tmp.b;
    } else {
        sel = D_00707AE0;
        p->range.a = sel.a;
        tmp.a = sel.a;
        p->range.b = sel.b;
        tmp.b = sel.b;
    }
}
