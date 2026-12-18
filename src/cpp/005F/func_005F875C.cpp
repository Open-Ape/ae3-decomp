#include "common.h"

struct Item {
    virtual int kind() = 0;
};
struct Registry {
    virtual void first() = 0;
    virtual void second() = 0;
    virtual Item *find(s128 key) = 0;
};
extern "C" int func_00221644();
extern "C" s128 D_0071AEE0;

extern "C" bool func_005F875C(void *self)
{
    Registry *registry = (Registry *)func_00221644();
    if (registry) {
        Item *item = registry->find(D_0071AEE0);
        if (item && item->kind() == 0x29)
            return false;
    }
    return true;
}
