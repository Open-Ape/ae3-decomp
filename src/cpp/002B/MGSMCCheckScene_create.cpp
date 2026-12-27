#include "common.h"

extern int MGSMCCheckScene_vtable;
struct Item {
    int *table;
    bool flag;
    u8 gap[11];
    int value;
    Item() : table(&MGSMCCheckScene_vtable), flag(false), value(0) {}
};
extern Item *D_006939C8;
/* Makes the memory card check that comes before Mesal Gear Solid. */
extern "C" void *MGSMCCheckScene_create() {
    return D_006939C8 = new Item;
}
