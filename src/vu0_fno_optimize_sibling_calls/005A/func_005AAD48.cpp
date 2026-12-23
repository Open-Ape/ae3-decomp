#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. Vectors travel as 128-bit integers and only
   become float vectors inside an operation. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Layouts inferred from the interpolation resets and the accesses below. */
struct VectorTrack { f32 time, duration; s32 curve, pad; u128 value, start, end; };
struct ScalarTrack { f32 time, duration; s32 curve; f32 value, start, end; };
struct Track { VectorTrack path; ScalarTrack height; };

struct Actor {
    u8 pad0[0xF0];
    f32 turnTime, turnDuration;
    u8 padF8[8];
    f32 turnValue, turnStart, turnEnd;
    u8 pad10C[0x200 - 0x10C];
    Track velocity;
    u8 pad260[0x2E8 - 0x260];
    u8 effect[0x3D0 - 0x2E8];
    u8 sound[0x838 - 0x3D0];
    f32 airTime;
    u8 pad83C[4];
    s32 mode;
    u8 pad844[0x898 - 0x844];
    f32 distance;
};

struct Jump;
typedef s32 (Jump::*Handler)();

struct Jump {
    u8 pad0[0x20];
    Actor *actor;
    u8 pad24[8];
    Handler next;
    u8 pad34[8];
    f32 rise;
    u8 pad40[4];
    s32 effect;
};

struct Settings { u8 pad0[0x2C]; f32 rise, pad30, speed; };
struct Motion { u8 pad0[0x34]; f32 rate; };
struct Node { u8 pad0[0x148]; Motion *motion; };
struct Player { u8 pad0[8]; Node *node; };

extern "C" {
void func_00332428(void *, s32);
void func_0033E2AC(Actor *, s32);
s32 func_003439A0(Actor *, s32);
Player *func_00344D90(Actor *);
u128 func_003451A0(Actor *);
void func_00348C24(void *, s32);
s32 func_00351218(Jump *);
f32 func_0044C3A8(u128);
u128 func_0047DACC(u128, f32);
extern f32 D_00635488;
extern Settings *D_00697CF4;
extern const Handler D_00710B80;
}

static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    /* matching device: issue min.s before the load that follows it. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline u128 WithY(u128 v, f32 y)
{
    Pair xy;
    /* matching device: interleave the new Y with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(zw, xy);
}

static inline u128 Scale(u128 v, f32 f) { return (u128)__builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v); }

static inline void SetVelocity(Actor *actor, u128 v)
{
    u128 flat = func_0047DACC(v, 0.0f);
    actor->velocity.path.value = flat;
    actor->velocity.path.end = flat;
    actor->velocity.path.start = flat;
    actor->velocity.path.time = actor->velocity.path.duration = 0.0f;
    f32 y = func_0044C3A8(v);
    actor->velocity.height.value = y;
    actor->velocity.height.end = y;
    actor->velocity.height.start = y;
    actor->velocity.height.time = actor->velocity.height.duration = 0.0f;
}

/* State entry: jump with the given rise, or the default one, keeping the horizontal speed while there is input. */
extern "C" s32 func_005AAD48(Jump *self)
{
    Actor *actor = self->actor;
    actor->mode = 0x22;
    if (actor->airTime >= 0.25f)
        func_00348C24(actor->sound, 2);
    func_0033E2AC(actor, self->effect);

    u128 motion = 0;
    func_00332428(actor->effect, 10);
    f32 turn = actor->turnValue;
    actor->turnEnd = turn;
    actor->turnStart = turn;
    actor->turnDuration = 0.0f;
    actor->turnTime = 0.0f;
    if (func_003439A0(actor, 2)) {
        u128 direction = func_003451A0(actor);
        f32 speed = actor->distance / (D_00635488 * 13.0f);
        speed = Min(speed, 1.0f) * 0.66666f;
        speed *= D_00697CF4->speed;
        motion = Scale(direction, speed);
    }
    f32 rise = self->rise == 0.0f ? D_00697CF4->rise : self->rise;
    SetVelocity(actor, WithY(motion, rise));
    func_00344D90(actor)->node->motion->rate = 1.0f;
    self->next = D_00710B80;
    return func_00351218(self);
}
