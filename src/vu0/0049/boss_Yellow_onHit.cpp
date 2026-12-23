// boss_Yellow_onHit: damage handler of this boss. Ignores hits while disabled, repeated hits and hits by its own side,
// records the others and starts the matching reaction. Field names are inferred from their use.
/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic on VU0. */
#include "common.h"
#include "m2c_ee_packed.h"

namespace {
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

struct Hit {
    s128 direction, point;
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
struct boss_Yellow {
    u8 pad[0x4C];
    u32 mode;
    u8 gap50[8];
    s32 state;
    u8 gap5C[0x1F];
    bool active;
    f32 delay;
    u8 gap80[0xC8];
    bool charging;
    u8 gap149[0x6B];
    f32 recoil, recoilTime;
    u8 gap1BC[0x9C4];
    u8 stun[0x1A74];
    f32 pushTime;
    u8 gap25F8[8];
    Vec pushDirection;
    s128 pushOffset;
    u8 gap2620[0x40];
    f32 pushSpeed;
    u8 gap2664[0x10];
    f32 current, base;
    u8 gap267C[0x14];
    u8 timer[0x40];
    u8 meter[0x30];
    History hits;
    void *guard;
};
}

extern "C" {
extern const s128 D_006C3770; /* enemy */
bool func_00108AB8();
s32 func_0044BE58(History *, Hit *);
void func_001043E8(void *, s32, u8);
s32 func_00208CE8(void *, Hit *);
void func_0010A590(void *, f32);
void func_0010A71C(void *);
void func_0010CD14(void *);
s32 func_002460BC();
void func_002464B0(void *, s32, f32, f32);
}

/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

/* matching device: reduce the lane mask of the 128-bit comparison to a flag. */
static inline s32 equal(s128 a, s128 b)
{
    Words t = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 r;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

/* matching device: interleave the new Y with X before restoring Z and W. */
static inline Vec setY(s128 v, f32 y)
{
    s128 lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, d);
}

static inline void push(boss_Yellow *p, Vec v, f32 speed, f32 time)
{
    p->pushDirection = normalize(v);
    p->pushSpeed = speed;
    p->pushTime = time;
    p->pushOffset = 0;
}

static inline bool enabled(boss_Yellow *p) { return p->mode < 2; }
static inline bool ready(boss_Yellow *p) { return p->active && p->delay <= 0.0f; }

static inline bool reduce(boss_Yellow *p, f32 amount)
{
    f32 value = p->base - amount;
    if (p->current < value)
        return false;
    p->current = value;
    return true;
}

/* Read the slot before wrapping the write index. */
static inline void record(History *ring, Hit *hit, boss_Yellow *p)
{
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;
}

extern "C" s32 boss_Yellow_onHit(boss_Yellow *p, void *source, s32 part, Hit *hit)
{
    if (!func_00108AB8())
        return 0;
    if (!enabled(p))
        return 0;
    if (p->state == 0x11)
        return 0;
    if (!ready(p))
        return 0;
    if (equal(hit->kind, D_006C3770))
        return 2;
    if (part == -1) {
        History *ring = &p->hits;
        p->charging = false;
        record(ring, hit, p);
        func_0010CD14(p->stun);
        func_002464B0(p->timer, func_002460BC(), 0.1f, 1.0f);
        func_001043E8(p, 0x10, 1);
        func_0010A71C(p->meter);
        return 1;
    }
    History *ring = &p->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    record(ring, hit, p);
    func_00208CE8(p->guard, hit);
    f32 amount = hit->amount;
    if (!reduce(p, amount))
        return 1;
    func_0010A590(p->meter, amount);
    push(p, setY(hit->direction, 0.0f), hit->amount * p->recoil, p->recoilTime);
    return 1;
}
