#include "common.h"
struct Name { u128 a, b; };
struct Item {
    int *table;
    bool flag;
    Name key;
    int data[8];
    u8 block[16];
};
extern int StrDemoScene_vtable;
extern "C" void ProcessList_construct(void **);
/* Makes the scene of a real-time demo after which the game goes on with its first scene; nothing calls it. */
extern "C" Item *StrDemoScene_createBeforeStart(const Name *key) {
    Item *p = new Item;
    p->flag = false;
    p->key = *key;
    p->table = &StrDemoScene_vtable;
    p->data[2] = 0;
    p->data[7] = 0;
    p->data[1] = 4;
    ProcessList_construct((void **)p->block);
    return p;
}
