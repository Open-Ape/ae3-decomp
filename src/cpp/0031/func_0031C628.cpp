#include "common.h"

struct Item {
    u128 key;
    s32 f10;
    u8 pad[0xC];
};

extern "C" void func_0057F5AC(Item **, u32);

extern "C" void func_0031C628(Item **items, u32 n)
{
    u32 i;

    func_0057F5AC(items, n);
    for (i = 0; i < n; i++) {
        Item *p = (Item *)operator new(sizeof(Item));
        items[i] = p;
        p->key = 0;
        p->f10 = 0;
    }
}
