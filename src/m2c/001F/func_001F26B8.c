#include "common.h"

typedef struct { void **cur; void **first; void **last; void ***node; } It;
typedef struct { u8 pad[0x18]; It start; } D;
void *func_004D0154(It *);
void _ZdlPv(void *);
void func_004CFD68(D *);

void func_001F26B8(D **pp) {
    It it;
    D *d;
    it.cur = (*pp)->start.cur;
    it.first = (*pp)->start.first;
    it.last = (*pp)->start.last;
    it.node = (*pp)->start.node;
    func_004D0154(&it);
    _ZdlPv(*it.cur);
    d = *pp;
    if (d->start.cur != d->start.first) {
        d->start.cur--;
    } else {
        func_004CFD68(d);
    }
}
