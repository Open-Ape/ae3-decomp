#include "common.h"

typedef struct {
    u8 pad00[0x68];
    f32 key;
} Item;

typedef struct {
    void *start;
    Item **items;
    s32 count;
} List;

/* After insertion or rescoring, moves higher ratings forward in one pass that can leave entries out of order. */
void AimList_sortPass(List *list)
{
    s32 i, j, best;

    if (list->count < 2)
        return;
    for (i = 0; i < list->count; i++) {
        f32 key = list->items[i]->key;

        best = i;
        for (j = i + 1; j < list->count; j++) {
            if (key < list->items[j]->key)
                best = j;
        }
        if (best != i) {
            Item *tmp = list->items[best];
            list->items[best] = list->items[i];
            list->items[i] = tmp;
        }
    }
}
