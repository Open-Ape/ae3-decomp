#include "common.h"
#include "mmi.h"

typedef struct {
    u8 pad[0x60];
    u128 name[2];
} NameOwner;

int func_001E3EC4(const NameOwner *owner)
{
    int empty = 0;
    if (EQ128_ZERO(owner->name[0]))
        empty = EQ128_ZERO(owner->name[1]) != 0;
    return empty ^ 1;
}
