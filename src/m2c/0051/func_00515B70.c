#include "common.h"

typedef struct {
    u128 v;
} Item;

Item *func_00515B70(Item *start, Item *end, Item *out)
{
    while (start != end) {
        if (out)
            *out = *start;
        ++start;
        ++out;
    }
    return out;
}
