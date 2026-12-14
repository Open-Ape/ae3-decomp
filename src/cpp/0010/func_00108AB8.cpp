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
extern "C" s128 D_006B9850;

extern "C" bool func_00108AB8()
{
    Registry *registry = (Registry *)func_00221644();
    {
        Item *item = registry->find(D_006B9850);
        if (item && item->kind() == 0xF)
            return false;
    }
    return true;
}
