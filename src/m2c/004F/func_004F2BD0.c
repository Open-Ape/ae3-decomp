#include "common.h"

/* The bounds enclose an array of pointers. Slot zero returns a byte predicate. */
typedef struct Item Item;
struct Item {
    s32 (**table)(Item *);
};

typedef struct {
    u8 pad[8];
    Item **begin, **end;
    s32 reserved;
    u8 ready;
} List;

s32 func_004F2BD0(List *list)
{
    if (list->ready)
        return 1;

    Item **it = list->begin;
    for (;;) {
        if (it == list->end)
            return 0;
        Item *item = *it++;
        if ((u8)item->table[0](item)) {
            return 1;
        }
    }
}
