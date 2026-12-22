/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins and -fno-optimize-sibling-calls
   keeps the last calls before the shared epilogue. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Actor {
    u8 pad[0xE0];
    Vec facing;
    u8 padF0[0x210 - 0xF0];
    s128 velocity;
    u8 pad220[0x24C - 0x220];
    f32 climb;
    u8 pad250[0x334 - 0x250];
    s32 ground;
    u8 pad338[0x84C - 0x338];
    s32 phase;
    u8 pad850[0x898 - 0x850];
    f32 airTime;
};
struct Action;
typedef void (Action::*State)();
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    State next;
    u8 pad34[4];
    f32 speed, accel;
};

extern "C" {
extern const State D_0070FF80, D_00710018;
extern f32 D_00635488;
f32 func_00345160(Actor *);
s128 func_003451A0(Actor *);
s32 func_00351218(Action *);
f32 func_005A63B8(Action *);
f32 func_005A6330(Action *);
s32 func_00344E14(Actor *);
s32 func_003439A0(Actor *, s32);
f32 func_0036DBF4(f32);
void func_00345570(Actor *, f32);
void func_005A6444(Action *, Actor *);
s32 func_00350988();
void func_00345610(Actor *, f32, f32, f32, f32);
s32 func_005A7490(Action *);
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert the new Y before restoring the upper pair. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

static inline f32 Dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: read the low word of the sum. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(d));
    return x;
}

static inline f32 Length(Vec v)
{
    return __builtin_sqrtf(Dot(v, v));
}

static inline bool OnGround(Actor *actor)
{
    return actor->ground == 4;
}

static inline bool IsCrawling()
{
    return func_00350988() == 3;
}

/* Slides the actor and slows it down while it steers against its direction; leaves when the slope or timer ends. */
extern "C" s32 func_005A5DDC(Action *self)
{
    Actor *actor = self->actor;
    s32 phase = actor->phase;
    if (phase != 0) {
        if (phase != 1)
            return 0;
    }
    s32 tilt = func_00345160(actor) >= 0.98f ? 2 : 0;
    if (!tilt) {
        self->next = D_0070FF80;
        return func_00351218(self);
    }
    self->speed = func_005A63B8(self);
    self->accel = func_005A6330(self);
    if (func_00344E14(actor)) {
        self->next = D_00710018;
        return func_00351218(self);
    }
    if (!OnGround(actor)) {
        f32 speed = Length((Vec)SetY(SetY(actor->velocity, actor->climb), 0.0f));
        f32 dot = Dot((Vec)func_003451A0(actor), actor->facing);
        if (func_003439A0(actor, 2) && speed < 0.5f && dot < func_0036DBF4(0.3490658f)) {
            func_00345570(actor, 0.8f);
            self->speed *= 0.6f;
            self->accel *= 0.6f;
        }
        func_00345570(actor, 0.9f);
    }
    func_005A6444(self, actor);
    actor->airTime += D_00635488;
    func_00345610(actor, IsCrawling() ? 0.6108651f : 0.40142566f, 0.25f, 8.0f, 0.06f);
    return func_005A7490(self);
}
