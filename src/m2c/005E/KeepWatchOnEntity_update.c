#include "common.h"

typedef struct Sub { void (**vt)(struct Sub *, int); } Sub;
typedef struct { u8 pad[0x4C]; unsigned int state; } Item;
typedef struct {
    u8 pad[0x80];
    u8 list[0x20];
    Sub sub;
} KeepWatchOnEntity;

Item *entities_find_0020B130(void *);

static inline u8 IsIdle(Item *it)
{
    return it->state < 2;
}

void KeepWatchOnEntity_update(KeepWatchOnEntity *p)
{
    Item *it = entities_find_0020B130(p->list);
    if (!it)
        p->sub.vt[0](&p->sub, 1);
    else if (!IsIdle(it))
        p->sub.vt[0](&p->sub, 1);
}
