#include "common.h"

extern int MGSTitleScene_vtable;
struct Item {
    int *table;
    bool flag;
    u8 gap[3];
    int value;
    u8 rest[20];
    Item() : table(&MGSTitleScene_vtable), flag(false), value(0) {}
};
extern Item *D_00693ED0;
/* Creates the title screen of Mesal Gear Solid as next scene and keeps a pointer to it. */
extern "C" void *MGSTitleScene_create() {
    return D_00693ED0 = new Item;
}
