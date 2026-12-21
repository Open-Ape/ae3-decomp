/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

namespace {
/* Hit fields inferred from the five-quadword copy and the duplicate check. */
struct Hit {
    s128 direction, position;
    f32 amount;
    u8 pad24[12];
    s128 kind;
    s64 id;
    u8 pad48[8];
};
struct History { Hit entry[8]; s32 next; };
struct Name { s128 lo, hi; };
typedef float Vec __attribute__((vector_size(16)));
struct Body { u8 gap[0x40]; s128 position; Vec facing; };
struct Settings { u8 gap[0x23C]; f32 extra; };
struct Source {
    virtual void slot0();
    virtual void slot1();
    virtual void *find(s128);
};
struct State {
    virtual void slot0();
    virtual void slot1();
    virtual s32 get();
};
struct Owner { u8 gap[4]; State *state; };
struct Handler { virtual s32 get(); };
struct Actor {
    u8 gap[0x34];
    Settings *settings;
    Body *body;
    u8 gap3C[0x84];
    History hits;
    Hit last;
    u8 gap3A0[0x358];
    s32 disabled;
    u8 gap6FC[0x20];
    u8 state[0x14];
    Source *source;
    u8 gap734[0x6C];
    Handler *handler;
    u8 gap7A4[0x18];
    f32 health;
    u8 gap7C0[0x150];
    u8 effect[0xA0], trigger[0x10];
};
}

extern "C" {
s32 func_0044BE58(History *, Hit *);
s32 func_001807B8(void *);
s32 func_00221668(s32);
extern s32 D_0064991C, D_0063F498[];
extern const s128 D_006D3C10;
extern const Name D_006D3C20;
s32 func_002216C0(Source *);
s32 func_0018904C(Owner *, s32);
s128 func_0017DB40(void *);
s32 func_0020D244(s128, s128, f32, f32);
void func_00239630(void *);
s32 func_004C43BC(f32);
void func_00180A5C(void *, s32);
void func_001A73CC(const Name *, s128, f32);
}

static inline Vec normalized(Vec v)
{
    /* matching device: use the constant W lane of vf0 for the numerator. */
    register Vec zero asm("vf0");
    /* The squared length and the unit vector are one variable, so the result takes the length register. */
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(zero, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 result;
    /* matching device: extract the low word of the packed dot product. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(d));
    return result;
}

extern "C" s32 func_001A81A0(Actor *p, Owner *owner, Source *source, s32 part, Hit *hit)
{
    History *ring = &p->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;
    if (p->disabled)
        return 0;
    if (!func_001807B8(source))
        return 0;

    s32 vehicle = source->find(D_006D3C10) != 0;
    s32 player = func_00221668((s32)source) || func_002216C0(source);
    s32 weak = part == 0xB8 && dot(p->body->facing, normalized((Vec)hit->direction)) > 0.0f;
    if (vehicle && p->handler->get() == 41)
        weak = dot(p->body->facing, normalized((Vec)hit->direction)) > 0.0f;
    if (!weak && player && !D_0064991C)
        return 3;

    p->last = *hit;
    if (owner->state->get() == 6)
        func_0018904C(owner, 2);
    f32 amount = hit->amount;
    p->health -= amount;
    if (weak) {
        s128 effect = func_0017DB40(p->effect);
        f32 strength = hit->amount;
        func_0020D244(effect, hit->direction, strength, 3.0f);
        func_00239630(p->trigger);
        p->health -= p->settings->extra;
    } else {
        s128 position = p->body->position;
        Name name;
        name = D_006D3C20;
        func_001A73CC(&name, position, 1.0f);
    }
    if (p->health > 0.0f) {
        p->source = source;
        func_00180A5C(p->state, D_0063F498[func_004C43BC(amount)]);
    } else {
        func_0018904C(owner, 4);
    }
    return 1;
}
