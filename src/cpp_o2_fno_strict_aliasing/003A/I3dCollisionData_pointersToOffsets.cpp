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

extern "C" void I3dCollisionBox_pointersToOffsets(void *, Header *);

/* Turns all addresses in a collision file back into offsets, the state before loading, unless that has happened
 * already. The game never uses it. */
extern "C" s32 I3dCollisionData_pointersToOffsets(Header *h) {
    int i;
    if (h->relative == 1)
        return 0;
    int size = h->size;
    for (i = 0; i < size; i++)
        adjust(&h->table[i], -(u32)h);
    adjust((void **)&h->table, -(u32)h);
    int count = h->count;
    for (i = 0; i < count; i++) {
        Group *g = (Group *)((i * 12) + (s32)h->groups);
        int n = g->count;
        for (int j = 0; j < n; j++) {
            I3dCollisionBox_pointersToOffsets(g->items[j].b, h);
            adjust(&g->items[j].c, -(u32)h);
            adjust(&g->items[j].a, -(u32)h);
            adjust(&g->items[j].b, -(u32)h);
        }
        adjust((void **)&g->items, -(u32)h);
        adjust(&g->data, -(u32)h);
    }
    adjust((void **)&h->groups, -(u32)h);
    h->relative = 1;
    return 0;
}
