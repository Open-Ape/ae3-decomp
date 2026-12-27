/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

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
struct Name {
    Words v[2];
    Name(const Name &o)
    {
        v[0] = o.v[0];
        v[1] = o.v[1];
    }
};
struct Body { u8 gap[0x40]; Words position; Vec facing; };
struct Settings { u8 gap[0x23C]; f32 extra; };
struct State {
    virtual void slot0();
    virtual void slot1();
    virtual s32 get();
};
struct Owner { u8 gap[4]; State *state; };
struct Actor {
    u8 gap[0x20];
    Settings *settings;
    Body *body;
    u8 gap28[0x58];
    History hits;
    Hit last;
    u8 gap360[0x308];
    u8 state[0x94];
    f32 health;
    bool guarded, open;
    u8 gap702[0xAE];
    u8 trigger[0x438];
    bool active;
};

extern "C" {
s32 boss_HitHistory_isNew(History *, Hit *);
s32 enemy_isHurtBy(void *);
extern s32 D_0063F540[];
extern const Name D_006D4990;
s32 zak_ape_ufo_Machine_dispatch(Owner *, s32);
s32 playWeakPointHit(s128, s128, f32, f32);
void Pulse_onHit(void *);
s32 hit_level_classifyDamage(f32);
void hit_level_Machine_dispatch(void *, s32);
void sufo_playSound(Name, Words, f32);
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

/* Records a hit once, applies its damage and picks the reaction. */
extern "C" s32 enemy_MonkeyUfo_onHit(Actor *self, Owner *owner, void *source, s32, Hit *hit)
{
    History *ring = &self->hits;
    if (!boss_HitHistory_isNew(ring, hit))
        return 0;
    s32 index = self->hits.next;
    s32 slot = ring->next;
    self->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;
    if (!enemy_isHurtBy(source))
        return 0;

    self->last = *hit;
    f32 amount = hit->amount;
    self->health -= amount;
    if (owner->state->get() != 5
        && dot(self->body->facing, normalized((Vec)self->last.direction)) > 0.0f) {
        s128 direction = hit->direction;
        s128 position = hit->position;
        playWeakPointHit(position, direction, amount, 1.7f);
        Pulse_onHit(self->trigger);
        self->health -= self->settings->extra;
    } else {
        Words position = self->body->position;
        sufo_playSound(D_006D4990, position, 1.0f);
    }
    bool protect = self->guarded && !self->open;
    if (self->health > 0.0f || protect) {
        hit_level_Machine_dispatch(self->state, D_0063F540[hit_level_classifyDamage(amount)]);
    } else {
        self->active = false;
        zak_ape_ufo_Machine_dispatch(owner, 3);
    }
    return 1;
}
