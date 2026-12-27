#include "common.h"

struct Item {
    int value;
    bool a, b, c, d;
    int index;

    Item() : value(0) { d = a = b = c = true; }
};

/* Makes the switches for touch, display and collision of an object, all on at the start. */
extern "C" void EntitySwitches_construct(Item **out, int x) {
    Item *p = new Item;
    *out = p;
    p->index = x;
}
