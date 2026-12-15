#include "common.h"

inline void *operator new(unsigned int, void *p) throw() { return p; }

struct Item_0023A1E4 {
    u8 pad[0x20];
    s32 a, b, c, d;
    Item_0023A1E4() : a(0), b(0), c(0), d(0) {}
};

struct Pool_0023A1E4 {
    s32 unk0;
    Item_0023A1E4 *items;
    s32 count;
};

extern "C" Item_0023A1E4 *func_0023A1E4(Pool_0023A1E4 *p)
{
    s32 n = p->count;
    Item_0023A1E4 *e = new (&p->items[n]) Item_0023A1E4();
    p->count = n + 1;
    return e;
}
