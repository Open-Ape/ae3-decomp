/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"
#include "game/entity/parts.h"

namespace {
/* Contact fields inferred from the five-quadword copy and the duplicate check. */
struct Contact {
    s128 direction, position;
    f32 amount;
    u8 pad24[12];
    s128 kind;
    s64 id;
    u8 pad48[8];
};
struct History { Contact entry[8]; s32 next; };
struct Name { s128 lo, hi; };
typedef float Vec __attribute__((vector_size(16)));
struct Body { u8 gap[0x40]; s128 position; Vec facing; };
struct Settings { u8 gap[0x23C]; f32 extra; };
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
    Contact last;
    u8 gap3A0[0x358];
    s32 disabled;
    u8 gap6FC[0x20];
    u8 state[0x14];
    Entity *source;
    u8 gap734[0x6C];
    Handler *handler;
    u8 gap7A4[0x18];
    f32 health;
    u8 gap7C0[0x150];
    u8 effect[0xA0], trigger[0x10];
};
}

extern "C" {
s32 boss_HitHistory_isNew(History *, Contact *);
s32 enemy_isHurtBy(void *);
s32 isPlayer(s32);
extern s32 D_0064991C, D_0063F498[];
extern const s128 D_006D3C10; /* "vehicleIF" */
extern const Name D_006D3C20;
s32 isSlingshot(Entity *);
s32 zak_srb_nrm_Machine_dispatch(Owner *, s32);
s128 Zenmai_getPosition(void *);
s32 playWeakPointHit(s128, s128, f32, f32);
void Pulse_onHit(void *);
s32 hit_level_classifyDamage(f32);
void hit_level_Machine_dispatch(void *, s32);
void srb_playSound(const Name *, s128, f32);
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

/* Checks the hit part and direction for a weak point, which normally lets player and slingshot attacks through the
 * robot's armor. */
extern "C" s32 enemy_MonkeyRobot_onHit(Actor *p, Owner *owner, Entity *source, s32 part, Contact *hit)
{
    History *ring = &p->hits;
    if (!boss_HitHistory_isNew(ring, hit))
        return 0;
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;
    if (p->disabled)
        return 0;
    if (!enemy_isHurtBy(source))
        return 0;

    s32 vehicle = source->query(D_006D3C10) != 0;
    s32 player = isPlayer((s32)source) || isSlingshot(source);
    s32 weak = part == 0xB8 && dot(p->body->facing, normalized((Vec)hit->direction)) > 0.0f;
    if (vehicle && p->handler->get() == 41)
        weak = dot(p->body->facing, normalized((Vec)hit->direction)) > 0.0f;
    if (!weak && player && !D_0064991C)
        return 3;

    p->last = *hit;
    if (owner->state->get() == 6)
        zak_srb_nrm_Machine_dispatch(owner, 2);
    f32 amount = hit->amount;
    p->health -= amount;
    if (weak) {
        s128 effect = Zenmai_getPosition(p->effect);
        f32 strength = hit->amount;
        playWeakPointHit(effect, hit->direction, strength, 3.0f);
        Pulse_onHit(p->trigger);
        p->health -= p->settings->extra;
    } else {
        s128 position = p->body->position;
        Name name;
        name = D_006D3C20;
        srb_playSound(&name, position, 1.0f);
    }
    if (p->health > 0.0f) {
        p->source = source;
        hit_level_Machine_dispatch(p->state, D_0063F498[hit_level_classifyDamage(amount)]);
    } else {
        zak_srb_nrm_Machine_dispatch(owner, 4);
    }
    return 1;
}
