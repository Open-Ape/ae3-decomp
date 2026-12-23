#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Layout inferred from the shot states of this actor. */
typedef float Vec __attribute__((vector_size(16)));
struct Tween {
    f32 time, duration;
    f32 (*curve)(f32);
    s32 active;
    f32 value, from, to;
};
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x5C - 0x30];
    f32 height;
    u8 pad60[0xE0 - 0x60];
    s128 facing;
    u8 padF0[0x17C - 0xF0];
    Tween turn;
    u8 pad198[0x260 - 0x198];
    s128 offset;
    u8 pad270[0x310 - 0x270];
    s128 muzzle;
    u8 pad320[0x48C - 0x320];
    s32 flags;
    u8 pad490[0x7C8 - 0x490];
    s32 blend;
    u8 pad7CC[0x840 - 0x7CC];
    s32 motion;
};
struct State { void (*handler)(); s32 adjustment; };
struct Owner;
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Owner *owner;
    State next;
    u8 beam[8];
    s32 delay;
    u8 pad44[0x50 - 0x44];
    bool spin;
    u8 pad51[3];
    u8 trail[4];
};
struct Random;

/* matching device: insert Y with pextlw to keep the scalar in its integer register. */
static inline Vec setY(s128 v, f32 y)
{
    s128 lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

/* The result keeps its own register before it reaches the caller's variable. */
static inline f32 pick(bool first, f32 a, f32 b) { return first ? a : b; }

/* matching device: preserve operand order in the scalar minimum. */
static inline f32 least(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
}

extern "C" {
extern const State D_0070AA98;
extern Random D_00698E48;
s32 func_003439A0(Actor *, s32);
s128 func_003451A0(Actor *);
void *func_003277E4(Owner *, void *, s128, s128, void *);
void func_00351324(Action *, void *);
void func_00327278(s128, s128, s128, f32);
s32 func_0036F508(Random *, s32, s32);
f32 func_0036F548(Random *, f32, f32);
s32 func_00350970();
f32 func_0057F644(f32);
s32 func_00351218(Action *);

/* matching device: vf0 supplies the zero vector. */
register Vec unit asm("vf0");

s32 func_00586434(Action *self)
{
    Actor *actor = self->actor;
    actor->flags = 0x1030;
    actor->motion = 0x20;
    if (self->spin)
        self->delay = 6;
    s128 muzzle = actor->muzzle;
    s128 aim = func_003439A0(actor, 2) ? func_003451A0(actor) : actor->facing;
    func_00351324(self, func_003277E4(self->owner, self->beam, muzzle, aim, self->trail));

    Vec dir = (Vec)aim;
    Vec back = __builtin_mips5900_vsub(15, unit, unit, unit);
    Vec ahead = __builtin_mips5900_vmulf(15, dir, 20.0f, dir);
    Vec eye = setY(actor->position, actor->height);
    Vec front = __builtin_mips5900_vadd(15, eye, ahead, ahead);
    Vec drop = (Vec)m2c_ee_vec4_bits(0.0f, -20.0f, 0.0f, 0.0f);
    back = __builtin_mips5900_vsub(15, back, dir, back);
    Vec below = __builtin_mips5900_vadd(15, front, drop, dir);
    func_00327278((s128)front, (s128)below, (s128)back, 2.0f);
    actor->blend = 0;
    if (self->spin) {
        f32 turn = pick(func_0036F508(&D_00698E48, 0, 2), -6.28318453f, 6.28318453f);
        if (!func_0036F508(&D_00698E48, 0, 3))
            turn += turn;
        actor->turn.to = turn;
        f32 rest = 0.0f, duration = 0.6f;
        actor->turn.time = rest;
        actor->turn.value = rest;
        actor->turn.from = rest;
        actor->turn.duration = duration;
        actor->turn.time = least(rest, duration);
        actor->turn.curve = func_0057F644;
        actor->turn.active = 1;
        f32 height = func_0036F548(&D_00698E48, 6.0f, 8.0f);
        if (func_00350970() == 1)
            height -= 2.0f;
        /* matching device: pack the two pairs in reverse issue order. */
        s128 xy = m2c_ee_ppacw_bits(height, rest);
        s128 zw = m2c_ee_ppacw_bits(rest, rest);
        actor->offset = m2c_ee_ppacw(zw, xy);
    }
    void (*handler)() = D_0070AA98.handler;
    s32 adjustment = D_0070AA98.adjustment;
    self->next.handler = handler;
    self->next.adjustment = adjustment;
    /* matching device: the local reference keeps the last call from becoming a tail jump. */
    const s32 &value = func_00351218(self);
    return value;
}
}
