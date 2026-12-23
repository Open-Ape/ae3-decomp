#include "common.h"

typedef struct Obj Obj;
typedef s32 (*Fn)(Obj *);
struct Obj {
    Fn *vt;
};
typedef struct Pair {
    Obj *a;
    Obj *b;
} Pair;

extern s32 D_006A82A8[];
extern s32 D_006A82C0[];
void func_001815EC(s32 *, s32, s32, s32);

static inline s32 lookup(Pair *src, s32 x)
{
    if (x == 0) {
        x = src->b->vt[2](src->b);
    }
    return D_006A82C0[x];
}

s32 func_004AB060(Pair *self, Pair *p, s32 idx, s32 k)
{
    s32 x = D_006A82A8[k];
    s32 y = lookup(p, idx);
    func_001815EC((s32 *)self->b, p->a->vt[16](p->a), y, x);
    return 1;
}
