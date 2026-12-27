#include "common.h"

/* Layout inferred from the two name copies and the vector insertion. */
struct Name { u128 a, b; };

struct Item {
    Name name;
    s32 f20, f24, f28, f2C;
    s32 index, f34;

    Item(Name key, s32 i, s32 value) throw() : name(key)
    {
        f34 = value;
        index = i;
        f2C = f28 = f24 = f20 = 0;
    }
};

struct Iterator {
    Item **current;
    explicit Iterator(Item **const &p) : current(p) {}
    Item **const &base() const { return current; }
};

struct List {
    Item **start, **end, **limit;
    s32 pad, value;
    s32 size() const { return Iterator(end).base() - Iterator(start).base(); }
};

extern "C" void vector_insert_RevivePoint(List *, Iterator, Item *const &);

/* Adds a place where the player probably starts again after losing; it counts once all of its boxes have been touched
 * in order. */
extern "C" void IfcReviveEx_addPoint(List **self, const Name &key)
{
    Name name = key;
    Item *item = new Item(name, (*self)->size(), (*self)->value);
    /* matching device: reserve the aligned slot before the inserted pointer. */
    u8 allocator[16] __attribute__((aligned(16)));
    List *list = *self;
    Item **last = list->end;
    if (last != list->limit) {
        if (last)
            *last = item;
        list->end = last + 1;
    } else {
        vector_insert_RevivePoint(list, Iterator(last), item);
    }
}
