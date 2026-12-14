#include "common.h"

struct Name { u128 a, b; };
extern int D_006A3968;
extern int D_006BA2B0;

struct Base {
    int *table;
    int *type;
    Name name;
    bool flag;
    int value;

    Base(int *kind, Name key, bool on) : type(kind), name(key), flag(on) {}
};

struct Item : Base {
    Item(Name key) : Base(&D_006BA2B0, key, false) {
        table = &D_006A3968;
    }
};

extern "C" Item *func_004514D4(Item *src) {
    Item *item = new Item(src->name);
    item->value = src->value;
    return item;
}
