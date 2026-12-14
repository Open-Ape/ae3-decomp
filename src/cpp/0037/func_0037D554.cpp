// Constructor of the class destroyed by func_0037D62C (vtable D_006B5880): allocates its holder, whose constructor
// clears the five item pointers and the count. Retail keeps both constructor copies: the base-object one (C2) at
// 0x0037D554 and the complete-object one (C1) at 0x0037D5C0.
#include "common.h"
struct Array {
    s32 count;
    void *item[5];
    Array()
    {
        for (s32 i = 0; i < 5; i++) {
            void **p = item;
            p[i] = 0;
        }
        count = 0;
    }
};
struct Holder {
    s32 f0;
    Array items;
    Holder() { f0 = 0; }
};
struct HolderPtr {
    Holder *p;
    void operator=(Holder *q) { p = q; }
};
struct C_006B5878 {
    HolderPtr holder;
    C_006B5878();
    virtual void key();
    virtual ~C_006B5878();
};

C_006B5878::C_006B5878()
{
    holder = new Holder;
}
