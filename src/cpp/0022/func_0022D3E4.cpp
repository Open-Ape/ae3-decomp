#include "common.h"
struct Name { u128 a, b; };
struct Item {
    int *table;
    bool flag;
    Name key;
    int data[8];
    u8 block[16];
};
extern int D_006AE5D0;
extern "C" void func_0015A63C(void **);
extern "C" Item *func_0022D3E4(const Name *key) {
    Item *p = new Item;
    p->flag = false;
    p->key = *key;
    p->table = &D_006AE5D0;
    p->data[2] = 0;
    p->data[7] = 0;
    p->data[1] = 4;
    func_0015A63C((void **)p->block);
    return p;
}
