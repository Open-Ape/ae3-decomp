#include "common.h"

struct Name { u128 a, b; };
extern int D_006A3908;

struct Base {
    int *table;
    int *type;
    Name name;
    bool flag;

    Base(int *kind, Name key, bool on) : type(kind), name(key), flag(on) {}
};

struct Item : Base {
    Item(Name key, int *sourceType) : Base(sourceType, key, true) {
        table = &D_006A3908;
    }
};

extern "C" Item *func_00451740(Item *src) {
    return new Item(src->name, src->type);
}
