#include "name_compare.h"
typedef int v4si __attribute__((vector_size(16)));
typedef unsigned char u8;
typedef int s32;

struct Obj {
    u8 pad[0x300];
    v4si q0;
    v4si q1;
    bool IsZero() { return emptyName((u128)q0) && emptyName((u128)q1); }
};

extern "C" void Puppet_detachModel(void *, v4si *);

/* Gives a monkey the gadget that it has picked up and removes the part that it only wears without one. */
extern "C" void monkeyBody_takeGadget(u8 *self, u8 *a1)
{
    Obj *t6;
    *(u8 **)(self + 0x34) = a1;
    *(s32 *)(a1 + 4) = *(s32 *)(self + 0x14);
    t6 = *(Obj **)(self + 8);
    if (!t6->IsZero()) {
        Puppet_detachModel(*(void **)(self + 0x14), &t6->q0);
    }
}
