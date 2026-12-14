#include "common.h"

struct Name { u128 a, b; };
extern int D_006A3578;
extern int D_006BA018;

struct Base {
    int *table;
    int *type;
    Name name;
    bool flag;

    Base(Name key) : name(key) {
        type = &D_006BA018;
        flag = true;
        table = &D_006A3578;
    }
};

struct Item : Base {
    Item(Name key) : Base(key) {}
};

extern "C" Item *func_0044EBB0(Item *src) {
    return new Item(src->name);
}
