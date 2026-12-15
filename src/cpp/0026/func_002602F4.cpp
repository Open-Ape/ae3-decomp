#include "common.h"

struct N { N *next; N *prev; u8 val[8]; };
struct It { N *n; It() {} It(N *p) : n(p) {} It(const It &o) : n(o.n) {} };
struct List { N *node; };

extern "C" {
void *func_0044E420(u32);
void func_005113E4(void *, const void *);
}

static inline It Insert(const It &pos, const void *v)
{
    N *x = (N *)func_0044E420(0x10);
    void *d = x->val;
    if (d != 0) {
        func_005113E4(d, v);
    }
    x->next = pos.n;
    x->prev = pos.n->prev;
    pos.n->prev->next = x;
    pos.n->prev = x;
    return It(x);
}

extern "C" s32 func_002602F4(List *l, const void *v)
{
    Insert(It(l->node), v);
    return 1;
}
