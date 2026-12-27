/* matching device: -fno-schedule-insns */
#include "common.h"
#include "name_compare.h"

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
    return sameName(candidate->low, owner->key.low) && sameName(candidate->high, owner->key.high);
}

}

/* Remembers the last enemy place matching the full link name while assembling a group. */
extern "C" void enemy_PlaceByNameFinder_take(NameSelection *owner, const PackedName *candidate)
{
    if (hasName(owner, candidate))
        owner->selected = candidate;
}
