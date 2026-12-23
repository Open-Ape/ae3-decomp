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
struct Source {
    u8 pad[0x10];
    Name name;
    u8 gap30[0x28];
    s32 state;
};
struct Actor {
    u8 pad[0x4C];
    u32 mode;
    u8 gap50[0x8];
    s32 state;
    u8 gap5C[0x1F];
    u8 active;
    f32 delay;
    u8 gap80[0x60];
    void *model;
    u8 gapE4[0xC];
    s128 position, direction;
    u8 gap110[0x20];
    void *other;
    u8 gap134[0x7C];
    u8 extended;
    u8 gap1B1[0x1AF];
    u8 effect[0x40];
    u8 gap3A0[0x1C84];
    f32 current, base;
    u8 gap202C[0x204];
    History hits;
    void *table;
    u8 gap24C4[0x8AC];
    u8 meter[9];
    u8 show, hide;
};

extern "C" {
extern const char D_006BF9E0[], D_006C0830[], D_006C08C0[], D_006C08D0[];
extern const s128 D_006C08B0;
bool func_00108AB8();
void func_0010A590(void *, f32);
void func_0010CD14(void *);
void func_0010EFE0(void *, const char *);
s32 func_00208CE8(void *, Hit *);
Actor *entities_find_0020B130(Name *);
s32 func_002216C0(Source *);
void func_0027651C(void *, s32);
void Octaword_fromText(Name *, const char *);
s128 func_0044BD3C(f32, f32, f32, f32);
s32 func_0044BE58(History *, Hit *);
void func_0047EA1C(void *);
s32 func_0047EA84();
void *func_0047EB04(s32);
s32 sprintf(char *, const char *, ...);
}

static inline bool enabled(Actor *p)
{
    return p->mode < 2;
}

static inline bool ready(Actor *p)
{
    return p->active && p->delay <= 0.0f;
}

static inline s32 equal(s128 a, s128 b)
{
    s128 eq = m2c_ee_pceqw(a, b);
    s32 same;
    /* matching device: reduce the comparison to a 32-bit flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(eq));
    return same;
}

static inline bool sameName(Source *source, const Name &name)
{
    /* matching device: compare both packed halves of the name. */
    return equal(source->name.lo, name.lo) && equal(source->name.hi, name.hi);
}

static inline bool reduce(Actor *p, f32 amount)
{
    f32 value = p->base - amount;
    if (p->current < value)
        return false;
    p->current = value;
    return true;
}

static inline bool inFirstState(Actor *target)
{
    return target && target->state == 1;
}

/* The zero vector stands in when the actor is missing. */
static inline s128 positionOf(Actor *t)
{
    if (!t) return func_0044BD3C(0, 0, 0, 0);
    return t->position;
}
static inline s128 directionOf(Actor *t)
{
    if (!t) return func_0044BD3C(0, 0, 0, 0);
    return t->direction;
}

extern "C" s32 boss_Specter_onHit(Actor *p, Source *source, s32 part, Hit *hit)
{
    char label[32];
    Name name;
    if (!func_00108AB8())
        return 0;
    if (!enabled(p))
        return 0;

    Octaword_fromText(&name, D_006C0830);
    if (inFirstState(entities_find_0020B130(&name)))
        return func_002216C0(source) ? 3 : 0;
    Octaword_fromText(&name, D_006C08C0);
    if (sameName(source, name))
        return 0;
    /* matching device: compare the packed kind in all four lanes. */
    if (m2c_ee_eq128(hit->kind, D_006C08B0))
        return 2;
    if (!p->extended && part >= 100)
        return 0;
    if (!ready(p))
        return 0;
#ifndef VERSION_SCPS_15096
    if (p->state == 6 && part != -1)
        return 0;
#endif

    History *ring = &p->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;
    func_00208CE8(p->table, hit);
    f32 amount = hit->amount;
    func_0010A590(p->meter, amount);
    if (!reduce(p, amount))
        return 1;
    if (p->state == 6) {
        s128 *position = &p->position;
        s32 id = func_0047EA84();
        sprintf(label, D_006C08D0, id);
        Octaword_fromText(&name, label);
        *position = positionOf(entities_find_0020B130(&name));
        s128 *direction = &p->direction;
        sprintf(label, D_006C08D0, id);
        Octaword_fromText(&name, label);
        *direction = directionOf(entities_find_0020B130(&name));

        func_0027651C(p->model, 1);
        func_0027651C(p->other, 1);
        func_0010EFE0(p->model, D_006BF9E0);
        func_0010EFE0(p->other, D_006BF9E0);
        for (s32 i = 0; i < 3; ++i) {
            void *item = func_0047EB04(i);
            if (item)
                func_0047EA1C(item);
        }
        func_0010CD14(p->effect);
        p->hide = 0;
        p->show = 1;
        p->delay = 1.0f;
    }
    return 1;
}
