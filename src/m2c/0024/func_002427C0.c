#include "common.h"

typedef struct {
    u128 r[4];
} Mtx;

typedef struct {
    u8 pad0[0x20];
    Mtx m;
    s32 handle;
    u8 x64[4];
    s32 v68;
    u8 pad6c[4];
    s32 v70;
} Src;

typedef struct {
    s32 handle;
    s32 v70;
    void *p64;
    s32 v68;
    void *fn;
    s32 zero;
    Mtx *m;
} Out;

extern u8 D_006490D0;
extern void func_003A8340(s32, u8);
extern void func_00242340(void);

void func_002427C0(Out *o, Src *s, Mtx *m)
{
    s32 h = s->handle;
    o->handle = h;
    func_003A8340(h, D_006490D0);
    s32 v70 = s->v70;
    s32 v68 = s->v68;
    o->m = m;
    *m = s->m;
    o->v70 = v70;
    o->p64 = s->x64;
    o->v68 = v68;
    o->fn = func_00242340;
    o->zero = 0;
}
