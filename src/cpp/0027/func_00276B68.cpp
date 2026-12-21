#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: reduce the four EE comparison lanes to a scalar flag. */
static inline s32 equal(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 inverted = ~(u64)packed;
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inverted) : "t5");
    return result;
}

/* Inferred from the name lookup and the two playback slots at offset 0xD8. */
struct Name {
    s128 lo, hi;
    bool matches(s32 lowMatches, s128 high) const {
        return lowMatches && equal(hi, high);
    }
};

struct Info {
    u32 flags;
    u8 pad[0x1C];
    f32 rate;
};

struct Slot {
    u8 pad[0x10];
    Info *info;
    u8 pad14[4];
    u8 mode, pad19, savedMode, pad1B;
    f32 rate, weight;
    struct Playback { s32 id; f32 time; } current, previous;
    f32 blend, pad38, duration, step;
    u8 pad44, flag, pad46[3], blending, pad4A[2];
};

struct Actor {
    u8 pad[0x20];
    void *table;
    u8 pad24[0xB4];
    Slot slots[2];
    s32 active;
    u8 changed;
};

extern "C" {
extern Name D_006ED830;
extern f32 D_00635484;
void *func_0025F0CC();
s32 func_0025F14C(void *, const Name *);
Info *func_001BDDE4(void *, const Name &);

s32 func_00276B68(Actor *self, const Name &name, u8 force, u32 index, f32 time)
{
    const s128 lo = D_006ED830.lo;
    const s128 hi = D_006ED830.hi;
    Name key;
    s128 mask = m2c_ee_pceqw(name.lo, lo);
    s128 packed = m2c_ee_ppach(0, mask);
    u64 inverted = ~(u64)packed;

    key = D_006ED830;
    s32 low;
    /* matching device: finish the stack copy before testing the low half and reserve t5 as scratch. */
    asm("sltiu %0,%1,1" : "=r"(low) : "r"(inverted), "m"(key) : "t5");
    if (name.matches(low, hi))
        return 0;
    if (index >= 2)
        return 0;

    u8 *base = (u8 *)self + index * sizeof(Slot);
    Slot &slot = *(Slot *)(base + 0xD8);
    /* matching device: keep the new ID in s2 across the rate lookup. */
    register s32 id asm("s2") = func_0025F14C(func_0025F0CC(), &name);
    if (id < 0)
        return 0;
    s32 old = ((Slot *)(base + 0xD8))->current.id;
    if (!force && id == old)
        return 0;

    if (self->table) {
        key.lo = name.lo;
        key.hi = name.hi;
        Info *info = func_001BDDE4(self->table, key);
        f32 *rate = &((Slot *)(base + 0xD8))->rate;
        f32 value = info ? info->rate : 1.0f;
        /* matching device: compute the rate address before selecting the default. */
        asm("swc1 %1,0(%0)" : : "r"(rate), "f"(value) : "memory");
    } else {
        ((Slot *)(base + 0xD8))->rate = 1.0f;
    }

    if (old >= 0) {
        slot.previous = slot.current;
        slot.blend = 1.0f;
    } else {
        slot.blend = 0.0f;
    }
    slot.current.id = id;
    slot.current.time = time;
    /* matching device: finish the playback update before loading the flags. */
    asm("" : : "m"(slot.current.time) : "memory");
    if ((slot.info->flags & 0x400) && slot.info->rate == 0.0f)
        slot.blending = 0;
    slot.weight = 1.0f;
    if (slot.blending)
        slot.step = 1.0f / (D_00635484 * slot.duration);
    else
        slot.blend = 0.0f;
    slot.savedMode = slot.mode;
    if (index)
        self->active = 2;
    self->changed = 1;
    slot.flag = 0;
    return 1;
}
}
