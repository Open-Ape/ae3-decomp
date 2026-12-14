#include "common.h"

struct Name { u128 a, b; };
extern int D_006A36C8;
extern int D_006BA208;

struct Base {
    int *table;
    int *type;
    Name name;
    bool flag;

    Base(Name key) : name(key) {
        type = &D_006BA208;
        flag = true;
        table = &D_006A36C8;
    }
};

struct Item : Base {
    Item(Name key) : Base(key) {}
};

extern "C" Item *func_00450320(Item *src) {
    return new Item(src->name);
}
