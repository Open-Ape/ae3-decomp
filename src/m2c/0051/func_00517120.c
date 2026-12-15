#include "common.h"

typedef struct {
    u128 v[2];
} Name;

typedef struct {
    Name a;
    s32 c;
    s32 d;
} Item;

Item *func_00517120(Item *start, Item *end, Item *out)
{
    while (start != end) {
        if (out) {
            out->a = start->a;
            out->c = start->c;
            out->d = start->d;
        }
        ++start;
        ++out;
    }
    return out;
}
