#include "common.h"

typedef struct {
    u128 v[3];
} Item;

Item *func_00513E78(Item *start, Item *end, Item *out)
{
    while (start != end) {
        if (out)
            *out = *start;
        ++start;
        ++out;
    }
    return out;
}
