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
extern "C" s128 D_0071C140;

extern "C" bool func_003827C4()
{
    Registry *registry = (Registry *)func_00221644();
    if (registry) {
        Item *item = registry->find(D_0071C140);
        if (item && item->kind() == 0x23)
            return true;
    }
    return false;
}
