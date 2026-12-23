#include "common.h"

typedef struct Entry {
    s32 pad0[4];
    s32 flags;
    struct Entry *self;
    s32 id;
    s32 pad1[9];
} Entry;

typedef struct Pool {
    s32 counter;
    Entry *entries;
    s32 count;
} Pool;

s32 DIntr(void);
s32 EIntr(void);

Entry *_sceRpcGetPacket(Pool *p)
{
    Entry *e;
    s32 i;
    s32 id;

    DIntr();
    e = p->entries;
    for (i = 0; i < p->count; i++, e++) {
        if (!(e->flags & 1)) {
            e->flags = (i << 16) | 5;
            if (++p->counter == 1) {
                id = p->counter++;
            } else {
                id = p->counter;
            }
            e->self = e;
            e->id = id;
            EIntr();
            return e;
        }
    }
    EIntr();
    return 0;
}
