#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Layout inferred from the shot states of this actor. */
typedef float Vec __attribute__((vector_size(16)));
struct Actor {
    u8 pad[0x10];
    u8 body[0xD0 - 0x10];
    s128 scale;
    u8 padE0[0x330 - 0xE0];
    f32 distance;
    u8 pad334[0x3D0 - 0x334];
    u8 sound[0x90];
    f32 rate;
};
struct State { void (*handler)(); s32 adjustment; };
struct Owner {
    u8 pad[0xB0];
    s128 aim, last;
    f32 charge;
    s32 shots;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[6];
    bool released;
    u8 pad2B;
    Owner *owner;
    State next;
    u8 pad38[4];
    f32 limit;
    u8 pad40[0x51 - 0x40];
    bool warned, fired;
    u8 pad53;
    u8 effect[4], handle[4];
    f32 time, rising;
};
struct Effect { s32 duration; u8 pad[0x40 - 4]; s128 scale; };
struct Random;

static inline bool ready(Owner *owner) { return owner->charge <= 0.0f && owner->shots > 0; }

static inline f32 getY(Vec v)
{
    f32 y;
    /* matching device: extract the signed low word after rotating Y into place. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w((s128)v)));
    return y;
}
}

extern "C" {
extern const State D_0070AAB8;
extern const char D_0070AAC0[];
extern f32 D_00635488;
extern Random D_00698E48;
f32 func_0036F548(Random *, f32, f32);
void func_003482C0(void *, void *, s32, const char *, f32);
void func_003555C4(void *);
Effect *func_001652A8(void *);
Effect *func_0016533C(void *);
s128 func_0047DACC(s128, f32);
void func_00588E54(Owner *);
s32 func_003439A0(Actor *, s32);
State *func_00327B38(Owner *, s128, s32);
State *func_00351218(Action *);
}

/* The upper bound comes first, which sets the order of the two constants. */
static inline f32 randomUpTo(f32 high, f32 low) { return func_0036F548(&D_00698E48, low, high); }

/* The aiming update shared by the shot states. */
static inline State *updateAim(Action *self)
{
    Actor *actor = self->actor;
    actor->scale = func_0047DACC(0, 3.0f);
    func_00588E54(self->owner);
    if (self->released && func_003439A0(actor, 4)) {
        self->fired = true;
        Owner *owner = self->owner;
        return func_00327B38(owner, owner->aim, 1);
    }
    return 0;
}

extern "C" State *func_0058666C(Action *self)
{
    Actor *actor = self->actor;
    bool done = false;
    self->time += D_00635488;
    if (ready(self->owner) && self->limit - 0.15f < self->time && !self->warned) {
        func_003482C0(self->actor->sound, self->handle, 3, D_0070AAC0, randomUpTo(1.0f, 0.7f));
        self->warned = true;
    }
    Owner *owner = self->owner;
    f32 rise = getY(__builtin_mips5900_vsub(15, (Vec)owner->aim, (Vec)owner->last, (Vec)owner->last));
    if (actor->distance < 6.0f && rise > 0.05f) {
        f32 rate = actor->rate;
        self->rising += rate;
        if (self->rising >= 0.15f) {
            done = true;
            func_003555C4(actor->body);
            Effect *effect = func_001652A8(self->effect);
            effect->scale = m2c_ee_vec4_bits(0.1f, 0.4f, 0.1f, 0.0f);
            func_0016533C(self->effect)->duration = 0;
        }
    } else {
        self->rising = 0.0f;
    }
    State *next;
    if (done || self->released) {
        void (*handler)() = D_0070AAB8.handler;
        s32 adjustment = D_0070AAB8.adjustment;
        self->next.handler = handler;
        self->next.adjustment = adjustment;
        next = func_00351218(self);
    } else {
        next = updateAim(self);
    }
    return next;
}
