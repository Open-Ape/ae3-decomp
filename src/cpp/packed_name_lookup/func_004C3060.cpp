/* matching device: -fno-schedule-insns */
#include "common.h"
#include "mmi.h"

namespace {
struct PackedName {
    u128 low, high;
};

struct NameSelection {
    u8 pad[0x10];
    PackedName key;
    const PackedName *selected;
};

static inline bool hasName(const NameSelection *owner, const PackedName *candidate)
{
    return EQ128(candidate->low, owner->key.low) && EQ128(candidate->high, owner->key.high);
}

}

extern "C" void func_004C3060(NameSelection *owner, const PackedName *candidate)
{
    if (hasName(owner, candidate))
        owner->selected = candidate;
}
