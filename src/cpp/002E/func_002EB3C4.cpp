#include "common.h"

extern int D_006B08A8;
struct Item {
    int *table;
    bool flag;
    u8 gap[3];
    int value;
    u8 rest[20];
    Item() : table(&D_006B08A8), flag(false), value(0) {}
};
extern Item *D_00693ED0;
extern "C" void *func_002EB3C4() {
    return D_00693ED0 = new Item;
}
