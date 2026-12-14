#include "common.h"

struct Name { u128 a, b; };
extern int D_006A3998;
extern int D_006BA018;

struct Base {
    int *table;
    int *type;
    Name name;
    bool flag;
    int value;

    Base(int *kind, Name key, bool on) : type(kind), name(key), flag(on) {}
};

struct Item : Base {
    Item(Name key) : Base(&D_006BA018, key, true) {
        table = &D_006A3998;
    }
};

extern "C" Item *func_0045121C(Item *src) {
    Item *item = new Item(src->name);
    item->value = src->value;
    return item;
}
