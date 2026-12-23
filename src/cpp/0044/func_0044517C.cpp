#include "common.h"
#include "m2c_ee_packed.h"

/* Layout inferred from the duplicate check, the five-quadword copy and the damage calculation. */
struct Hit {
    s128 direction, position;
    f32 amount;
    u8 pad24[12];
    s128 kind, id;
};
struct History {
    Hit entry[8];
    s32 next;
};
struct Name { s128 lo, hi; };
struct Source { u8 pad[0x10]; Name name; };
struct Target { u8 pad[0xF0]; s128 position; };
struct Actor {
#ifdef VERSION_SCPS_15096
    u8 object[0x58];
#else
    u8 pad[0x10];
    u8 object[0x58];
#endif
    s32 state;
    u8 gap6C[0x1F];
    u8 active;
    f32 delay;
#ifdef VERSION_SCPS_15096
    u8 gap80[0x170];
#else
    u8 gap90[0x190];
#endif
    Name target;
    u8 gap240[0x1A44];
    f32 current, base, maximum;
    u8 gap1C90[0x50];
    u8 meter[0x10];
    u8 gap1CF0[0xC8];
    f32 threshold;
    u8 gap1DBC[0x24];
    History hits;
    void *table;
};

extern "C" {
extern const char D_006B8408[], D_006B91D0[];
extern const s128 D_006B91C0;
bool func_00108AB8();
s32 func_0044BE58(History *, Hit *);
void func_001043E8(void *, s32, u8);
void func_0010A590(void *, f32);
s32 func_00208CE8(void *, Hit *);
void Entity_kill(Target *);
Target *entities_find_0020B130(Name *);
void *ExploadeEntity_create(Name *, const char *, s128, s128, Target *);
void Octaword_fromText(Name *, const char *);
s32 func_0044BDD8(s128, s128);
}

typedef char v16qi __attribute__((vector_size(16)));

static inline s128 zeroBytes(s128 value)
{
    s128 mask;
    /* matching device: compare each byte directly against the zero register. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(value));
    return mask;
}

static inline bool matches(Source *source, const Name &pattern)
{
    /* matching device: keep the input name in the packed comparison register. */
    register s128 subject asm("t7") = source->name.lo;
    /* The second byte test is the builtin: links into an asm cost 0 cycles, so with two asm
     * tests the pattern load had the lower priority. One real insn in the chain lifts it
     * above the subject load. */
    s128 mask = (s128)__builtin_mips5900_pceqb((v16qi)zeroBytes(pattern.lo), (v16qi)(s128)0);
    s128 filtered = (s128)__builtin_mips5900_pand((m2c_ee_v2di)subject, (m2c_ee_v2di)mask);
    s128 eq = m2c_ee_pceqw(filtered, pattern.lo);
    s32 same;
    /* matching device: reduce the packed words with the inverted halfword mask. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(eq));
    return same && func_0044BDD8(source->name.hi, pattern.hi);
}

static inline bool ready(Actor *p)
{
    return p->active && p->delay <= 0.0f;
}

static inline bool reduce(Actor *p, f32 amount)
{
    f32 value = p->base - amount;
    if (p->current < value)
        return false;
    p->current = value;
    return true;
}

static inline f32 ratio(Actor *p)
{
    return p->current / p->maximum;
}

extern "C" s32 func_0044517C(Actor *p, Source *source, s32, Hit *hit)
{
    Name name, effect;
    if (!func_00108AB8())
        return 0;
    Octaword_fromText(&name, D_006B8408);
    if (matches(source, name))
        return 0;
    if (!ready(p))
        return 0;
    History *ring = &p->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;
    if (p->state == 16)
        return 1;
    /* matching device: compare the packed kind in all four lanes. */
    if (m2c_ee_eq128(hit->kind, D_006B91C0))
        return 2;

    func_00208CE8(p->table, hit);
    f32 amount = hit->amount;
    func_0010A590(p->meter, amount);
    if (!reduce(p, amount))
        return 1;
    if (ratio(p) < p->threshold)
        func_001043E8(p->object, 17, 1);
    if (ratio(p) < 0.0f)
        func_001043E8(p->object, 16, 1);

    name.lo = p->target.lo;
    name.hi = p->target.hi;
    Target *target = entities_find_0020B130(&name);
    if (target) {
        /* matching device: pack the unit Y direction from the scalar bit patterns. */
        s128 direction = m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f);
        Octaword_fromText(&effect, D_006B8408);
        ExploadeEntity_create(&effect, D_006B91D0, target->position, direction, target);
        Entity_kill(target);
    }
    return 1;
}
