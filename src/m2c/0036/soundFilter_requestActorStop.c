/* Appends an entry for the given name to the list at D_00698198. */
#include "common.h"
typedef struct { s128 a, b; } Name;
typedef struct { s32 id; s128 v[4]; } Item;
typedef struct { Item *start, *next, *limit; } List;
extern List D_00698198;
extern s32 D_006980F4;
void vector_insert_SoundStopRequest(List *, Item *, const Item *);

static inline void push_back(List *l, const Item *x)
{
    if (l->next != l->limit) {
        if (l->next)
            *l->next = *x;
        l->next++;
    } else {
        vector_insert_SoundStopRequest(l, l->next, x);
    }
}

void soundFilter_requestActorStop(const Name *n)
{
    Name key;
    Item item;
    key = *n;
    item.id = D_006980F4;
    item.v[0] = 0;
    item.v[1] = 0;
    item.v[2] = key.a;
    item.v[3] = key.b;
    push_back(&D_00698198, &item);
}
