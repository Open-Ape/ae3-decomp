#include "common.h"

void func_0020AD90(void *, s32, s32, s32, s32);
void entities_setRunningKinds(s32);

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

Item *getPlayer(void);
extern u128 D_0071A2D0;

void func_00381380(void)
{
    s32 handle[4];
    Item *world, *item;
    func_0020AD90(handle, 1, 2, 8, 0);
    entities_setRunningKinds(handle[0]);
    world = getPlayer();
    item = ((ItemVtbl *)world->vt)->find(world, D_0071A2D0);
    ((SetVtbl *)item->vt)->set(item, 1, 0);
}
