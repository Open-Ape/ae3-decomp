#include "common.h"

struct Name { u128 a, b; };
extern int D_006A36F8;
extern int D_006BA1F0;

struct Base {
    int *table;
    int *type;
    Name name;
    bool flag;

    Base(Name key) : name(key) {
        type = &D_006BA1F0;
        flag = true;
        table = &D_006A36F8;
    }
};

struct Item : Base {
    Item(Name key) : Base(key) {}
};

extern "C" Item *func_0044FD78(Item *src) {
    return new Item(src->name);
}
