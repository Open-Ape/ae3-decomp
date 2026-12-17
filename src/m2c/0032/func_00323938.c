#include "common.h"

struct Group {
    u8 pad[4];
    u8 *owner;
    u8 pad8[4];
    void **items;
    u32 index;
};
void func_003328CC(void *, s32);
void func_0033C35C(void *, s32);
s32 func_0033C3B4(void *);

void func_00323938(struct Group *group, u8 value)
{
    u32 idx = group->index;
    u32 valid = idx < 14U;

    if ((u8)valid) {
        /* matching device: add the byte offset to the array base in that order. */
        u32 offset = idx * 4;
        void *item = *(void **)((u32)group->items + offset);
        s32 old = func_0033C3B4(item);
        if (group->owner[0x43C]) {
            func_0033C35C(item, value);
            if (old != value)
                func_003328CC(item, value);
        }
    }
}
