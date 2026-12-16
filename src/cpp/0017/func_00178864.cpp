#include "common.h"

typedef struct { u8 pad[0x38]; s32 *a; s32 n; } X;
typedef struct { u8 pad[0x10]; void *h10; } U;
typedef struct { u8 pad[0x14]; U *u; X *x; } T;
typedef struct { u8 pad[0x20]; s32 h20; s32 h24; bool b28; u8 pad2; u8 b2A; } Q;
typedef struct { u8 pad[8]; T *t; u8 pad2[0x18]; U *h24; u8 a28[0x18]; } P;
typedef struct { u8 pad[0x42C]; s32 h42C; u8 pad2[0x98]; u8 a4C8[4]; } R;
extern "C" s32 func_0018B5E8(void *, s32);

/* bounded table read; inlined, so the bound stays in a register (li; slt) */
static inline s32 TableGet(X *x, s32 i)
{
    if (i < x->n) {
        return x->a[i];
    }
    return 0;
}

extern "C" s32 func_00178864(P *p) {
    T *t = p->t;
    X *x = t->x;
    U *u = t->u;
    Q *q;
    u->h10 = p->a28;
    p->h24 = u;
    q = (Q *)((u8 *)p + 0x20);
    {
        s32 v = TableGet(x, 11);
        q->h20 = v;
    }
    q->h24 = 0;
    q->b28 = false;
    ((R *)p)->h42C = 0;
    q->b2A = true;
    func_0018B5E8(((R *)p)->a4C8, 3);
    return 0;
}
