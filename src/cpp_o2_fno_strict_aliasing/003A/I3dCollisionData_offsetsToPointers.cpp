#include "common.h"

struct Item {
    u8 pad[0x24];
    void *a, *b, *c;
};

struct Group {
    void *data;
    u16 count;
    Item *items;
};

struct Header {
    u8 pad[0x10];
    u8 relative;
    u8 unk[3];
    u16 count;
    u16 size;
    Group *groups;
    void **table;
};

static inline void adjust(void **p, u32 offset) {
    if (*p == (void *)-1)
        *p = 0;
    if (*p)
        *p = (void *)((u32)*p + offset);
}

extern "C" void I3dCollisionBox_offsetsToPointers(void *, Header *);

/* Makes a loaded collision file usable by turning all its offsets into addresses; does nothing if that has happened
 * already. */
extern "C" s32 I3dCollisionData_offsetsToPointers(Header *h) {
    int i;
    if (h->relative == 0)
        return 0;
    u32 offset = (u32)h;
    int count = h->count;
    adjust((void **)&h->groups, offset);
    for (i = 0; i < count; i++) {
        Group *g = &h->groups[i];
        int n = g->count;
        adjust(&g->data, offset);
        adjust((void **)&g->items, offset);
        for (int j = 0; j < n; j++) {
            adjust(&g->items[j].b, offset);
            adjust(&g->items[j].a, offset);
            adjust(&g->items[j].c, offset);
            I3dCollisionBox_offsetsToPointers(g->items[j].b, h);
        }
    }
    int size = h->size;
    adjust((void **)&h->table, offset);
    for (i = 0; i < size; i++)
        adjust(&h->table[i], offset);
    h->relative = 0;
    return 0;
}
