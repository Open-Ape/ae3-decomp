// Constructor of an object with four vectors, an owner and a transform block at 0x50: clears the vectors and sets
// the flag at 0xC0. Retail keeps both constructor copies: the base-object one (C2) at 0x0037E75C and the
// complete-object one (C1) at 0x0037E7A8.
#include "common.h"

struct Block_0037E75C;
extern "C" {
void EntityTransform_construct(Block_0037E75C *) throw();
}

struct Block_0037E75C {
    u128 v[7];
    Block_0037E75C() { EntityTransform_construct(this); }
};

struct EntityModelSettings {
    u128 f0;
    u128 f10;
    u128 f20;
    u128 f30;
    s32 owner;
    Block_0037E75C block;
    s32 fC0;
    EntityModelSettings(s32 owner);
};

EntityModelSettings::EntityModelSettings(s32 o) : owner(o)
{
    u128 unused[2];

    f10 = 0;
    f20 = 0;
    f30 = 0;
    f0 = 0;
    fC0 = 1;
}
