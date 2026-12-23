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
    u8 pad0[0xE0];
    u128 facing;
    u8 padF0[0x200 - 0xF0];
    Track velocity;
    u8 pad260[0x2E8 - 0x260];
    u8 effect[0x3D0 - 0x2E8];
    u8 sound[0x400 - 0x3D0];
    f32 duration;
    u8 pad404[0x48C - 0x404];
    s32 flags;
    u8 pad490[0x840 - 0x490];
    s32 mode, submode;
};

struct Slip;
typedef s32 (Slip::*Handler)();

struct Slip {
    u8 pad0[0x20];
    Actor *actor;
    u8 pad24[8];
    Handler next;
    u8 pad34[0xA0 - 0x34];
    bool brief;
};

struct Name { s128 data[3]; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };

extern "C" {
Node *func_0031AF8C(void *, Name *, s32, f32);
void func_00332428(void *, s32);
void func_0033E2AC(Actor *, s32);
void func_00344798(Actor *);
void *func_00344DA0(Actor *);
void func_003497A8(void *, s32);
s32 func_00350FA8(Name *, const char *);
s32 func_00351218(Slip *);
f32 func_0044C3A8(u128);
u128 func_0047DACC(u128, f32);
extern const Handler D_00710830;
extern const char D_00710838[]; /* "dmg_s_slip" */
}

static inline u128 WithY(u128 v, f32 y)
{
    Pair xy;
    /* matching device: interleave the new Y with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(zw, xy);
}

static inline u128 Add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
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

/* State entry: throw the actor up and forwards and start the slip motion. */
extern "C" s32 func_005A9138(Slip *self)
{
    Actor *actor = self->actor;
    actor->flags = 0x1040;
    if (self->brief)
        actor->mode = 0x1B;
    else
        actor->mode = 0x26;
    func_00344798(actor);
    actor->submode = 1;

    u128 push = Scale(actor->facing, 0.4f);
    u128 carried = Scale(WithY(actor->velocity.path.value, actor->velocity.height.value), 0.8f);
    SetVelocity(actor, WithY(Add(push, carried), 90.0f));
    func_0033E2AC(actor, 12);

    Name name;
    func_00350FA8(&name, D_00710838);
    func_0031AF8C(func_00344DA0(actor), &name, 2, 1.0f)->part->enabled = 1;
    if (!self->brief)
        actor->duration = 3.0f;
    func_003497A8(actor->sound, 0x17);
    func_00332428(actor->effect, 11);
    self->next = D_00710830;
    return func_00351218(self);
}
