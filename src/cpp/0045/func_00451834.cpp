#include "common.h"

struct Name { u128 a, b; };
extern int D_006A38D8;
extern int D_006BA2B8;

struct Base {
    int *table;
    int *type;
    Name name;
    bool flag;
    int value;
    int field38;

    Base(int *kind, Name key, bool on) : type(kind), name(key), flag(on) {}
};

struct Item : Base {
    Item(Name key) : Base(&D_006BA2B8, key, false) {
        table = &D_006A38D8;
    }
};

extern "C" Item *func_00451834(Item *src) {
    Item *item = new Item(src->name);
    item->value = src->value;
    item->field38 = 0;
    return item;
}
