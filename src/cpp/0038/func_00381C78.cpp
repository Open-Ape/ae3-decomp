#include "common.h"

struct Item {
    int value;
    bool a, b, c, d;
    int index;

    Item() : value(0) { d = a = b = c = true; }
};

extern "C" void func_00381C78(Item **out, int x) {
    Item *p = new Item;
    *out = p;
    p->index = x;
}
