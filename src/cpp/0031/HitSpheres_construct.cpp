#include "common.h"

struct Item {
    u128 key;
    s32 f10;
    u8 pad[0xC];
};

extern "C" void HitSpheres_clear(Item **, u32);

/* Makes the given number of spheres with which a costume or gadget hits, all with radius 0 at first. */
extern "C" void HitSpheres_construct(Item **items, u32 n)
{
    u32 i;

    HitSpheres_clear(items, n);
    for (i = 0; i < n; i++) {
        Item *p = (Item *)operator new(sizeof(Item));
        items[i] = p;
        p->key = 0;
        p->f10 = 0;
    }
}
