#include "common.h"

struct Item {
    int value;
    bool a, b, c, d;
    int index;

    Item() : value(0) { d = a = b = c = true; }
};

/* Copy of the constructor for derived classes; all switches on; nobody calls it. */
extern "C" void EntitySwitches_construct_base(Item **out, int x) {
    Item *p = new Item;
    *out = p;
    p->index = x;
}
