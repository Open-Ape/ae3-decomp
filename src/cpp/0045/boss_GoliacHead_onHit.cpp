#include "common.h"
#include "m2c_ee_packed.h"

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
struct Name { s128 lo, hi; };
struct Source {
    u8 pad[0x10];
    Name name;
    u8 gap30[0x28];
    s32 state;
};
struct boss_GoliacHead {
    u8 pad[0x4C];
    u32 mode;
    u8 gap50[0x8];
    s32 state;
    u8 gap5C[0x1F];
    u8 active;
    f32 delay;
    u8 gap80[0x60];
    void *model;
    u8 gapE4[0x8C];
    f32 total;
    u8 gap174[0x44];
    Source *left, *right;
    u8 gap1C0[0x5E0];
    u8 first[0x40];
    u8 gap7E0[0xA0];
    u8 second[0x40];
    u8 gap8C0[0x340];
    u8 third[0x40];
    u8 gapC40[0x260];
    u8 timer[0x40];
    History hits;
};
}

extern "C" {
extern const char D_006BA928[], D_006BA958[], D_006BA978[], D_006BAFA0[], D_006BAFB0[];
bool func_00108AB8();
s32 func_0044BE58(History *, Hit *);
void func_001043E8(void *, s32, u8);
f32 func_00105D78(s32, s32, s32, f32);
void func_0010CD14(void *);
void func_0010EFE0(void *, const char *);
s32 func_001C561C();
void func_0020C0F8(f32, f32, f32, f32);
s32 func_002460BC();
void func_002464B0(void *, s32, f32, f32);
s32 func_00246F88(const char *, s32);
void Octaword_fromText(Name *, const char *);
}

static inline bool enabled(boss_GoliacHead *p)
{
    return p->mode < 2;
}

static inline bool ready(boss_GoliacHead *p)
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

extern "C" s32 boss_GoliacHead_onHit(boss_GoliacHead *p, Source *source, s32 part, Hit *hit)
{
    if (!func_00108AB8())
        return 0;
    if (!enabled(p))
        return 0;
    if (source == p->left || source == p->right) {
        func_0010EFE0(p->model, D_006BA978);
        func_0010CD14(p->first);
        func_0010CD14(p->second);
        func_002464B0(p->timer, func_002460BC(), 1.0f, 2.0f);
        func_001043E8(source, 2, 1);
        if (p->left->state == 2 && p->right->state == 2)
            func_001043E8(p, 2, 1);
        func_0020C0F8(2.0f, 2.0f, 1.0f, 0.0f);
        return 1;
    }

    Name name;
    Octaword_fromText(&name, D_006BAFA0);
    if (sameName(source, name))
        return 1;
    if (p->state == 6 && part == 0) {
        func_0010CD14(p->third);
        func_001043E8(p, 1, 1);
        func_002464B0(p->timer, func_002460BC(), 1.0f, 2.0f);
        return 2;
    }
    if (!ready(p))
        return 0;
    History *ring = &p->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    /* Read the slot before wrapping the write index. */
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;

    if (p->state == 3 || p->state == 5) {
        f32 amount = hit->amount;
        s32 table = func_00246F88(D_006BAFB0, func_001C561C());
        f32 value = func_00105D78(table, 0, 1, amount);
        s32 result = (s32)func_00105D78(table, 2, 3, amount);
        switch (result) {
        case 0:
            break;
        case 1:
            func_0010EFE0(p->model, D_006BA928);
            break;
        case 2:
            func_0010EFE0(p->model, D_006BA958);
            break;
        case 3:
            func_0010EFE0(p->model, D_006BA978);
            break;
        }
        if (result != 0) {
            func_001043E8(p, 5, 1);
            func_0010CD14(p->first);
            func_0010CD14(p->second);
        }
        p->total += value;
        func_0020C0F8(1.0f, 1.0f, 4.0f, 0.0f);
    }
    return 1;
}
