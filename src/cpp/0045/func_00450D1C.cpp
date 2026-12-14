#include "common.h"

struct Name { u128 a, b; };
extern int D_006A3A58;

struct Base {
    int *table;
    int *type;
    Name name;
    bool flag;
    int value;

    Base(int *kind, Name key, bool on) : type(kind), name(key), flag(on) {}
};

struct Item : Base {
    Item(Name key, int *sourceType) : Base(sourceType, key, true) {
        table = &D_006A3A58;
    }
};

extern "C" Item *func_00450D1C(Item *src) {
    Item *item = new Item(src->name, src->type);
    item->value = src->value;
    return item;
}
