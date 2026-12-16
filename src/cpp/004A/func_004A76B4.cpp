#include "common.h"

struct Item_004A76B4 {
    virtual void *Get();
};

struct Src_004A76B4 {
    virtual void v0();
    virtual void v1();
    virtual Item_004A76B4 *Find(u128);
};

extern "C" u128 D_006CF450;
extern "C" void *func_004A7418();
extern "C" void *func_004A916C(void *, s32);

extern "C" void *func_004A76B4(Src_004A76B4 *src)
{
    if (src == 0) {
        return func_004A916C(func_004A7418(), 0);
    }
    Item_004A76B4 *item = src->Find(D_006CF450);
    if (item == 0) {
        return 0;
    }
    void *p = item->Get();
    void *other = func_004A916C(func_004A7418(), 0);
    /* matching device: allocate the selected pointer independently. */
    register void *result asm("t6") = 0;

    if (p != other) result = p;
    return result;
}
