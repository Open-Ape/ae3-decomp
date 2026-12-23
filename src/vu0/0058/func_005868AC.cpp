// func_005868AC: enters the hovering state of the fire monkey: starts its loop, carries a quarter of the facing
// speed over, stops the turn and sets the shot delay. Field names are inferred from their use.
/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

namespace {
typedef float Vec __attribute__((vector_size(16)));
struct Actor {
    u8 pad[0xE0];
    Vec facing;
    u8 padF0[0x17C - 0xF0];
    f32 start, duration;
    f32 (*curve)(f32);
    s32 active;
    f32 current, initial, turn;
    u8 pad198[0x200 - 0x198];
    f32 rollX, rollY;
    u8 pad208[8];
    s128 velocity, velocity1, velocity2;
    f32 speedX, speedY, pad248, height, height1, height2;
    u8 pad258[0x330 - 0x258];
    f32 distance;
    u8 pad334[0x3D0 - 0x334];
    u8 sound[0x94];
    f32 scale;
    u8 pad468[0x48C - 0x468];
    s32 flags;
};
struct Action;
typedef s32 (Action::*State)();
struct Owner {
    u8 pad[0xD0];
    f32 charge;
    s32 shots;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Owner *owner;
    State next;
    u8 pad38[0x14];
    s32 frames;
    u8 pad50;
    bool warned;
    u8 pad52[6];
    u8 handle[4];
};
struct Params { f32 start, end, rate; };
struct Clip { s128 key[2]; Params params; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };
struct Random;

static inline bool ready(Owner *owner) { return owner->charge <= 0.0f && owner->shots > 0; }

/* matching device: use VU0 registers for vector arithmetic and insert Y with pextlw. */
static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline f32 smaller(f32 a, f32 b)
{
    f32 r;
    /* matching device: retain the hardware minimum for constant times. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline s32 truncate(f32 v)
{
    s32 r;
    f32 t;
    /* matching device: truncate in the FPU. */
    asm("cvt.w.s %0,%1" : "=f"(t) : "f"(v));
    asm("mfc1 %0,%1" : "=r"(r) : "f"(t));
    return r;
}
}

extern "C" {
extern const State D_0070AAF0;
extern const char D_0070AAC0[], D_0070AAF8[];
extern f32 D_00635484;
extern Random D_00698E48;
void func_0031ADC4(Params *, f32, f32);
s32 func_00350F54(Clip *, const char *, const Params *);
void *func_00344DA0(Actor *);
Node *func_0031AF8C(void *, Clip *, s32, f32);
s32 func_00343800(Actor *);
/* matching device: these two take the vector as s128; the definitions use u128 and a float vector. */
s128 func_0047DACC(s128, f32);
f32 func_0044C3A8(s128);
f32 func_003317FC(f32);
f32 func_0036F548(Random *, f32, f32);
void func_003482C0(void *, void *, s32, const char *, f32);
s32 func_00351218(Action *);
}

extern "C" s32 func_005868AC(Action *self)
{
    Actor *actor = self->actor;
    Clip clip;
    Params params;
    func_0031ADC4(&params, 1.0f, 15.0f);
    func_00350F54(&clip, D_0070AAF8, &params);
    func_0031AF8C(func_00344DA0(actor), &clip, 12, 1.0f)->part->enabled = 1;
    f32 rise = func_00343800(actor) ? 30.0f : 0.0f;
    Vec v = __builtin_mips5900_vmulf(15, actor->facing, 0.25f, actor->facing);
    v = __builtin_mips5900_vmulf(15, v, actor->scale, v);
    s128 velocity = setY((s128)v, rise);
    s128 flat = func_0047DACC(velocity, 0.0f);
    actor->velocity1 = actor->velocity2 = actor->velocity = flat;
    actor->rollY = 0.0f;
    actor->rollX = 0.0f;
    f32 height = func_0044C3A8(velocity);
    actor->height1 = actor->height2 = actor->height = height;
    actor->speedY = 0.0f;
    actor->speedX = 0.0f;
    f32 initial = actor->current;
    actor->start = 0.0f;
    actor->initial = initial;
    actor->turn = 0.0f;
    actor->duration = 0.2f;
    actor->start = smaller(0.0f, 0.2f);
    actor->curve = func_003317FC;
    actor->active = 1;
    if (ready(self->owner) && !self->warned) {
        func_003482C0(self->actor->sound, self->handle, 3, D_0070AAC0, func_0036F548(&D_00698E48, 0.7f, 1.0f));
        self->warned = true;
    }
    s32 delay = 18;
    if (40.0f <= actor->distance)
        delay = 50;
    self->frames = (s32)((delay + 0.499999f) * D_00635484 * 0.016666666f);
    actor->flags &= ~0x1000;
    self->next = D_0070AAF0;
    return func_00351218(self);
}
