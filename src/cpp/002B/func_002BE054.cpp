#include "common.h"

extern int D_006B0430;
struct Item {
    int *table;
    bool flag;
    u8 gap[3];
    int value;
    u8 rest[8];
    Item() : table(&D_006B0430), flag(false), value(0) {}
};
extern Item *D_006931D0;
extern "C" void *func_002BE054() {
    return D_006931D0 = new Item;
}
