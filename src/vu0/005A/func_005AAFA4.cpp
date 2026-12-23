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
    u8 pad0[0x200];
    Track velocity;
    u8 pad260[0x3D0 - 0x260];
    u8 sound[0x840 - 0x3D0];
    s32 mode, submode, pad848, step;
};

struct WallJump;
typedef s32 (WallJump::*Handler)();

struct WallJump {
    u8 pad0[0x20];
    Actor *actor;
    u8 pad24[8];
    Handler next;
    u8 pad34[0x40 - 0x34];
    bool landed;
};

struct JumpSettings { u8 pad0[0x40]; f32 rise, speed; };
struct Voices { s32 id[8]; };
struct Name { s128 data[3]; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };

extern "C" {
Node *func_0031AF8C(void *, Name *, s32, f32);
void func_0031ADC4(void *, f32, f32);
s32 func_003439A0(Actor *, s32);
void *func_00344DA0(Actor *);
f32 func_00345160(Actor *);
void func_003497A8(void *, s32);
s32 func_00350988();
void func_00350F54(Name *, const char *, void *);
s32 func_00351218(WallJump *);
f32 func_0044C3A8(u128);
u128 func_0047DACC(u128, f32);
extern JumpSettings *D_00697CF4;
extern const Voices D_00710B98;
extern const Handler D_00710BB8;
extern const char D_00710BC0[];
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

/* State entry: carry part of the current speed into the jump, start its motion and play a random voice. */
extern "C" s32 func_005AAFA4(WallJump *self)
{
    Actor *actor = self->actor;
    actor->mode = 0x22;
    actor->step = 3;
    u128 carried;
    if (func_003439A0(actor, 2)) {
        f32 factor = func_00345160(actor);
        carried = Scale(WithY(actor->velocity.path.value, actor->velocity.height.value), factor * D_00697CF4->speed);
    } else {
        carried = Scale(WithY(actor->velocity.path.value, actor->velocity.height.value), 0.5f);
    }
    void *sound = actor->sound;
    SetVelocity(actor, WithY(carried, D_00697CF4->rise));

    Name name;
    s128 blend[1];
    func_0031ADC4(blend, 1.0f, 1.0f);
    func_00350F54(&name, D_00710BC0, blend);
    func_0031AF8C(func_00344DA0(actor), &name, 0, 1.0f)->part->enabled = 1;

    const Voices voices = D_00710B98;
    func_003497A8(sound, voices.id[func_00350988()]);
    self->landed = false;
    self->next = D_00710BB8;
    return func_00351218(self);
}
