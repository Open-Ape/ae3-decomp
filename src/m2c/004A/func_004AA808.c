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

extern s32 D_006A8238[];
extern s32 D_006A8270[];
void func_001815EC(s32 *, s32, s32, s32);

static inline s32 lookup(Pair *src, s32 x)
{
    if (x == 0) {
        x = src->b->vt[2](src->b);
    }
    return D_006A8270[x];
}

s32 func_004AA808(Pair *self, Pair *p, s32 idx, s32 k)
{
    s32 x = D_006A8238[k];
    s32 y = lookup(p, idx);
    func_001815EC((s32 *)self->b, p->a->vt[39](p->a), y, x);
    return 1;
}
