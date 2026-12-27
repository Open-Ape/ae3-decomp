#include "common.h"

typedef struct {
    int value;
    u16 pad, field;
    int gap;
} Item;
typedef struct {
    u8 pad[20];
    u16 n, m;
    Item *items;
    int *other;
} Table;

/* Returns the name of a part of a collision file, which is also the name of its bone, or 0 for a wrong index. */
int I3dCollisionData_getPartName(Table *p, int i)
{
    unsigned j = i & 65535;
    int result = 0;
    if (j < p->n)
        result = p->items[j].value;
    return result;
}
