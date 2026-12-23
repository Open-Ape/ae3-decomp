#include "common.h"

namespace {
/* Layout inferred from the duplicate check, the five-quadword copy and the damage calculation. */
struct Hit {
    s128 direction, unk10;
    f32 amount;
    u8 pad24[12];
    s128 kind;
    s64 id;
    u8 pad48[8];
};
struct History {
    Hit entry[8];
    s32 next;
};
struct boss_Blue2 {
    u8 pad[0xB04];
    f32 current, base, maximum;
    u8 gap[0x10];
    History hits;
    u8 gapDB0[4];
    u8 meter[0x30];
};
}

extern "C" {
bool func_00108AB8();
s32 func_0044BE58(History *, Hit *);
void func_0010A590(void *, f32);
void func_001043E8(boss_Blue2 *, s32, u8);
}

static inline bool reduce(boss_Blue2 *p, f32 amount)
{
    f32 value = p->base - amount;
    if (p->current < value)
        return false;
    p->current = value;
    return true;
}

static inline f32 ratio(boss_Blue2 *p)
{
    return p->current / p->maximum;
}

extern "C" s32 boss_Blue2_onHit(boss_Blue2 *p, void *, s32, Hit *hit)
{
    if (!func_00108AB8())
        return 0;
    History *ring = &p->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    /* Read the slot before wrapping the write index. */
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;

    if (ratio(p) < 0.0f)
        return 2;

    f32 amount = hit->amount;
    func_0010A590(p->meter, amount);
    if (!reduce(p, amount))
        return 1;
    if (ratio(p) < 0.0f)
        func_001043E8(p, 4, 1);
    return 1;
}
