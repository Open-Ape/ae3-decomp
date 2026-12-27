#include "common.h"

typedef struct {
    u128 v;
} Item;

/* Copies a range of points into new memory while room for more points is made. */
Item *vector_copyPointers_ZonePoint(Item *start, Item *end, Item *out)
{
    while (start != end) {
        if (out)
            *out = *start;
        ++start;
        ++out;
    }
    return out;
}
