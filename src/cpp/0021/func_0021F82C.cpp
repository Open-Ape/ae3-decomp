#include "common.h"

struct N { N *next; N *prev; };
struct It { N *n; It() {} It(N *p) : n(p) {} It(const It &o) : n(o.n) {} };
struct List { s32 pad; N *head; };

extern "C" {
bool func_004E3DAC(N *, s32);
N *func_004E3F40(N *, const s32 *);
}

static inline It Insert(N *h, const It &pos, const s32 &v)
{
    N *x = func_004E3F40(h, &v);
    x->next = pos.n;
    x->prev = pos.n->prev;
    pos.n->prev->next = x;
    pos.n->prev = x;
    return It(x);
}

extern "C" void func_0021F82C(List *l, s32 v)
{
    N *h = l->head;
    if (func_004E3DAC(h, v) == 0) {
        It r = Insert(h, It(h->next), v);
    }
}
