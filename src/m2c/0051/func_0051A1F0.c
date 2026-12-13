#include "common.h"

typedef struct {
    u128 v;
} Item;

Item *func_0051A1F0(Item *start, Item *end, Item *out)
{
    while (start != end) {
        if (out)
            *out = *start;
        ++start;
        ++out;
    }
    return out;
}
