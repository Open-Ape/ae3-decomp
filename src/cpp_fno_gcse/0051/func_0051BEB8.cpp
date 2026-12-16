/* matching device: -fno-gcse preserves the instruction order. */
#include "common.h"

struct Item_0051BEB8 {
    u8 pad0[0x114];
    s32 key;
};

static inline bool Less(Item_0051BEB8 *a, Item_0051BEB8 *b)
{
    s32 d = a->key - b->key;
    if (d != 0) {
        return d > 0;
    }
    return b < a;
}

struct Comp_0051BEB8 {
    bool operator()(Item_0051BEB8 *a, Item_0051BEB8 *b) const { return Less(a, b); }
};

extern "C" void func_0051BEB8(Item_0051BEB8 **last, Item_0051BEB8 *value, Comp_0051BEB8 comp)
{
    Item_0051BEB8 **prev = last - 1;
    while (Less(value, *prev)) {
        *last = *prev;
        last = prev;
        --prev;
    }
    *last = value;
}
