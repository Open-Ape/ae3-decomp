#include "common.h"

typedef struct { s128 first, second, third, tail; } Entry;
extern const s128 D_00707910;
void func_0020B3B8(void *);
void func_0020B2FC(void *, void *);
void _ZdlPv(void *);
void *_Znwj(u32);

void func_003150D0(Entry **self, const s128 *data)
{
    Entry *p = *self;
    if (p) {
        func_0020B3B8(&p->tail);
        _ZdlPv(p);
    }
    p = _Znwj(sizeof(Entry));
    p->first = data[0];
    p->second = data[1];
    p->third = D_00707910;
    func_0020B2FC(&p->tail, NULL);
    *self = p;
}
