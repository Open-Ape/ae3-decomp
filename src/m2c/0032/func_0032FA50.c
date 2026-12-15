#include "common.h"

typedef struct { u8 pad[0x368]; u64 id; } Entry;
extern u64 D_006A2F28;

void func_0032FA50(u8 *self)
{
    int i = 1;
    Entry **items = (Entry **)(self + 0x3C);
    do {
        Entry *p = *items++;
        if (p) {
            u64 id = D_006A2F28++;
            p->id = id;
        }
    } while (--i >= 0);
}
