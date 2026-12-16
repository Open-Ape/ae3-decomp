#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { v4si q[5]; } Big;
typedef struct { Big m; v4si a; v4si b; s32 f; s32 n; s32 kind; } Req;
void func_00108B18(void *, Req *);

static inline void Make(Req *r, Big m, v4si a, v4si b, s32 f, s32 n, s32 kind)
{
    r->m = m;
    r->a = a;
    r->b = b;
    r->f = f;
    r->n = n;
    r->kind = kind;
}

void func_00108BB4(void *o, v4si a, s32 n, Big m) {
    Req r;
    /* matching device: retain a scalar zero for the two packed lanes. */
    register s32 zero asm("t2") = 0;
    __asm__("" : "+r"(zero));
    v4si pair;
    /* matching device: pack two equal scalar lanes before broadcasting. */
    __asm__("ppacw %0,%1,%1" : "=r"(pair) : "r"(zero));
    Make(&r, m, a, __builtin_mips5900_ppacw(pair, pair), zero, n, 0);
    func_00108B18(o, &r);
}
