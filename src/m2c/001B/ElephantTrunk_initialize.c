#include "common.h"

typedef struct Node {
    struct Node *owner;
    s32 next;
} Link;

typedef struct {
    u8 pad[0x169];
    _Bool linked;
} Item;

/* Attaches the trunk controller to the elephant model and resets its bend when suction starts. */
void ElephantTrunk_initialize(Link *link, Item *item) {
    link->owner = (struct Node *)item;
    link->next = 0;
    item->linked = 1;
}
