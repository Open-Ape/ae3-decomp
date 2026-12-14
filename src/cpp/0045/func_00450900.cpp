#include "common.h"

struct Name { u128 a, b; };
extern int D_006A3668;
extern int D_006BA198;

struct Base {
    int *table;
    int *type;
    Name name;
    bool flag;

    Base(Name key) : name(key) {
        type = &D_006BA198;
        flag = true;
        table = &D_006A3668;
    }
};

struct Item : Base {
    Item(Name key) : Base(key) {}
};

extern "C" Item *func_00450900(Item *src) {
    return new Item(src->name);
}
