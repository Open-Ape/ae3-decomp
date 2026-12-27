#include "common.h"

extern int MGSGameoverScene_vtable;
struct Item {
    int *table;
    bool flag;
    u8 gap[3];
    int value;
    u8 rest[8];
    Item() : table(&MGSGameoverScene_vtable), flag(false), value(0) {}
};
extern Item *D_006931D0;
/* Makes the game over scene of Mesal Gear Solid when the player has died there. */
extern "C" void *MGSGameoverScene_create() {
    return D_006931D0 = new Item;
}
