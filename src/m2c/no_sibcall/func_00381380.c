#include "common.h"

void func_0020AD90(void *, s32, s32, s32, s32);
void func_0020B0E4(s32);

typedef struct Item Item;
typedef struct {
    void *f0, *f4;
    Item *(*find)(Item *, u128);
} ItemVtbl;
typedef struct {
    void *f0, *f4;
    void (*set)(Item *, s32, s32);
} SetVtbl;
struct Item {
    void *vt;
};

Item *func_00221644(void);
extern u128 D_0071A2D0;

void func_00381380(void)
{
    s32 handle[4];
    Item *world, *item;
    func_0020AD90(handle, 1, 2, 8, 0);
    func_0020B0E4(handle[0]);
    world = func_00221644();
    item = ((ItemVtbl *)world->vt)->find(world, D_0071A2D0);
    ((SetVtbl *)item->vt)->set(item, 1, 0);
}
