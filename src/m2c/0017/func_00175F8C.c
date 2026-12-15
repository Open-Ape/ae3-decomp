#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { u8 pad[0x40]; v4si q40; } Q;
typedef struct { u8 pad[0x14]; Q *q; u8 pad2[0x34]; void *h4C; } T;
typedef struct { u8 pad[8]; T *t; } S;
void func_002782E0(Q *);
v4si func_00186868(void *, v4si *);
void func_00276234(Q *, v4si *);

s32 func_00175F8C(S *p) {
    v4si a, b;
    func_002782E0(p->t->q);
    a = p->t->q->q40;
    b = func_00186868(p->t->h4C, &a);
    func_00276234(p->t->q, &b);
    return 0;
}
