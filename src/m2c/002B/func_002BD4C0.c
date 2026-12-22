#include "common.h"
typedef struct {
    u128 q;
} Vec;

typedef struct {
    u8 pad[0x40];
    Vec v[6];
} Obj2BD;

Obj2BD *func_002BD474(s32 a, s32 b, s32 c, Vec v, Vec w);

void func_002BD4C0(s32 a, s32 b, Vec v, Vec w, Vec c0, Vec c1, Vec c2, Vec c3, Vec c4, Vec c5)
{
    Obj2BD *o = func_002BD474(a, 0, b + 0x41, v, w);
    o->v[0].q = c0.q;
    o->v[5].q = c5.q;
    o->v[1].q = c1.q;
    o->v[2].q = c2.q;
    o->v[3].q = c3.q;
    o->v[4].q = c4.q;
    /* matching device: two empty statements that only name the rows and the saved registers. They keep the reloads
       of s1-s3 and ra after the fifth row, let s0 fill the load delay slot, and store the sixth row second. */
    asm("" : "+m"(o->v[5].q) : "m"(o->v[0].q));
    asm("" : "+m"(o->v[4].q) : "m"(o->v[2].q), "m"(o->v[5].q) : "s1", "s2", "s3", "$31");
}
