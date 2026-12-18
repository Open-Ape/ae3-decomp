#include "common.h"

/* Offsets 0 and 4 bound a range of object pointers. Slot 3 handles matching flags. */
typedef struct Item Item;
typedef void (*Visit)(Item *, s32, s32, s32, s32, s32);
struct Item {
    Visit *vtable;
    u8 pad[0x54];
    s32 flags;
};
typedef struct { Item **begin, **end; s32 pad, value; } Range;

s32 func_0051FBC8(Range *range, s32 arg, s32 mask, s32 index, s32 mode)
{
    s32 count = 0;
    s32 byte = mode & 0xFF;
    Item **it = range->begin;
    goto test;
visit:
    {
        Item *item = *it;
        s32 flags = item->flags;
        ++it;
        if (flags & mask) {
            item->vtable[3](item, range->value, arg, index, mask, byte);
            ++count;
        }
        ++index;
    }
test:
    if (it != range->end)
        goto visit;
    return count;
}
