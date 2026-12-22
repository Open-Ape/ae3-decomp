#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Offsets inferred from the accesses below and from the neighbouring states of this actor. */
struct Actor {
    u8 pad[0xE0];
    u128 direction;
    u8 padF0[0x48C - 0xF0];
    s32 flags;
    u8 pad490[0x84C - 0x490];
    s32 mode;
    u8 pad850[0x10];
    u128 aim;
};
struct Owner {
    u8 pad[4];
    Actor *actor;
    u8 pad8[0x64 - 8];
    s32 count;
    u8 pad68[0xD0 - 0x68];
    f32 charge;
    s32 shots;
};
struct Motion {
    u8 pad[0x10];
    u128 name;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    Motion *motion;
    u8 pad28[0x10];
    Owner *owner;
    s32 frame;
};
struct Sight {
    u128 offset;
    u128 direction;
    s32 kind;
    f32 range, angle, height;
    Sight(const u128 &o, u128 d, s32 k, f32 r, f32 a, f32 h)
    {
        offset = o;
        direction = d;
        kind = k;
        range = r;
        angle = a;
        height = h;
    }
};
struct Style {
    f32 size, alpha;
    s32 count;
    bool a, b, c, d;
    const char *effect;
    Style(f32 s, f32 al, s32 n, bool a_, bool b_, bool c_, bool d_, const char *e)
        : size(s), alpha(al), count(n), a(a_), b(b_), c(c_), d(d_), effect(e) {}
};

static inline bool ready(Owner *owner) { return owner->charge <= 0.0f && owner->shots > 0; }
}

extern "C" {
extern const u128 D_0070AA80;
extern const char D_0070ADE8[];
s32 func_003443DC(Actor *);
s32 func_00343800(Actor *);
s32 func_003439A0(Actor *, s32);
s32 func_00325F08(Owner *);
s32 func_003501C8(Actor *, const Sight &, s32, s32);
void *func_003278CC(Owner *, s32);
void *func_00327868(Owner *, const Style &, s32);
void *func_00327B38(Owner *, u128, s32);
void *func_00327B9C(Owner *);
void *func_00327BE0(Owner *);
}

namespace {
static inline bool mustReload(Owner *owner) { return owner->count >= 4 && !func_00343800(owner->actor); }
static inline s32 modeOf(Actor *actor) { return actor->mode; }
}

/* Picks the state that follows, or none. */
extern "C" void *func_0058894C(Action *self)
{
    Actor *actor = self->actor;
    void *next = 0;
    if (!(actor->flags & 0x1000)) {
        if (ready(self->owner)) {
            if ((modeOf(actor) == 2 || modeOf(actor) == 3) && func_003443DC(actor) &&
                (self->frame >= 1 && self->frame <= 12) && !m2c_ee_eq128(self->motion->name, D_0070AA80)) {
                next = func_003278CC(self->owner, func_00343800(actor));
            } else if (func_00325F08(self->owner)) {
                if (func_003501C8(actor, Sight(0, actor->direction, 8, 70.0f, 0.698131621f, 40.0f), 4, 19))
                    next = func_00327BE0(self->owner);
                else
                    next = func_00327868(self->owner,
                                         Style(70.0f, 0.4f, 8, false, false, true, true, D_0070ADE8), 0);
            }
        }
        if (!next) {
            if (func_003439A0(actor, 5))
                next = func_00327B38(self->owner, actor->aim, 0);
            else if (mustReload(self->owner))
                next = func_00327B9C(self->owner);
        }
    }
    return next;
}
