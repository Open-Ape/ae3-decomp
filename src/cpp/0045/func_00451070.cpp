#include "common.h"

struct Name { u128 a, b; };
extern int D_006A39C8;
extern int D_006BA290;

struct Base {
    int *table;
    int *type;
    Name name;
    bool flag;
    bool flag2;

    Base(int *kind, Name key, bool on) : type(kind), name(key), flag(on) {}
};

struct Item : Base {
    Item(Name key) : Base(&D_006BA290, key, true) {
        table = &D_006A39C8;
    }
};

extern "C" Item *func_00451070(Item *src) {
    Item *item = new Item(src->name);
    item->flag2 = false;
    return item;
}
