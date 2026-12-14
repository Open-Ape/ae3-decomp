#include "common.h"

struct Name { u128 a, b; };
extern int D_006A3698;
extern int D_006BA178;

struct Base {
    int *table;
    int *type;
    Name name;
    bool flag;

    Base(Name key) : name(key) {
        type = &D_006BA178;
        flag = true;
        table = &D_006A3698;
    }
};

struct Item : Base {
    Item(Name key) : Base(key) {}
};

extern "C" Item *func_00450510(Item *src) {
    return new Item(src->name);
}
