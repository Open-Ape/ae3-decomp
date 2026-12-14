#include "common.h"

struct Name { u128 a, b; };
extern int D_006A3A28;
extern int D_006BA2A0;

struct Base {
    int *table;
    int *type;
    Name name;
    bool flag;

    Base(int *kind, Name key, bool on) : type(kind), name(key), flag(on) {}
};

struct Item : Base {
    Item(Name key) : Base(&D_006BA2A0, key, false) {
        table = &D_006A3A28;
    }
};

extern "C" Item *func_00450E14(Item *src) {
    return new Item(src->name);
}
