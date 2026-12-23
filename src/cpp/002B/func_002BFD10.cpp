#include "common.h"

extern int D_006B04A0;
struct Item {
    int *table;
    bool flag;
    u8 gap[11];
    int value;
    Item() : table(&D_006B04A0), flag(false), value(0) {}
};
extern Item *D_006939C8;
extern "C" void *func_002BFD10() {
    return D_006939C8 = new Item;
}
