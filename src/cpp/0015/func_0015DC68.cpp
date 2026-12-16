#include "common.h"

inline void *operator new(unsigned int, void *p) throw() { return p; }

struct O { virtual s32 f0(); };
struct V { s32 *b; s32 *e; s32 *c; };

extern "C" void func_0049BF48(V *, s32 *, const s32 *);

static inline void Push(V *v, const s32 &x)
{
    if (v->e != v->c) {
        new ((void *)v->e) s32(x);
        ++v->e;
    } else {
        func_0049BF48(v, v->e, &x);
    }
}

extern "C" void func_0015DC68(V **pv, O *o)
{
    V *v = *pv;
    s32 x = o->f0();
    Push(v, x);
}
