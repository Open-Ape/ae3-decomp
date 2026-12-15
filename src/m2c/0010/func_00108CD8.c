#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { v4si q[5]; } Big;
typedef struct { Big m; v4si a; v4si b; f32 f; s32 n; s32 kind; } Req;
void func_00108B18(void *, Req *);

static inline void Make(Req *r, Big m, v4si a, v4si b, f32 f, s32 n, s32 kind)
{
    r->m = m;
    r->a = a;
    r->b = b;
    r->f = f;
    r->n = n;
    r->kind = kind;
}

void func_00108CD8(void *o, v4si a, v4si b, s32 n, f32 f, Big m) {
    Req r;
    Make(&r, m, a, b, f, n, 1);
    func_00108B18(o, &r);
}
