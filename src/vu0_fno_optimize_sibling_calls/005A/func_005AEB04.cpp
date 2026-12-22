#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic; -fno-optimize-sibling-calls keeps
   the last call an ordinary call. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* The track layouts are inferred from the interpolation and update calls. */
struct VectorTrack {
    f32 time, duration;
    s32 curve, pad;
    s128 value, start, end;
};

struct ScalarTrack {
    f32 time, duration;
    s32 curve;
    f32 value, start, end;
};

struct AngleTrack {
    f32 time, duration;
    s32 curve, pad;
    f32 value, start, end;
};

struct Pad {
    u8 pad0[0x40];
    Vec left;
    u8 pad50[0x10];
    f32 leftLength;
    u8 pad64[0x2C];
    Vec right;
    u8 padA0[0x30];
    f32 rightLength;
    u8 padD4[0x1C];
};

struct Actor {
    u8 pad0[0xE0];
    Vec facing;
    AngleTrack turn;
    u8 pad10C[0xF4];
    VectorTrack velocity;
    ScalarTrack climb;
    u8 pad258[0x1C8];
    Pad *pad;
};

struct Action {
    u8 pad0[0x20];
    Actor *actor;
};

extern "C" {
extern s32 D_00635470;
extern Pad D_00649730[];
s32 func_003439A0(Actor *, s32);
void func_0033E2AC(Actor *, s32);
s32 func_0033F318(Actor *, s32, s32);
void func_00345610(Actor *, f32, f32, f32, f32);
void func_00331B0C(VectorTrack *, Vec, f32);
void func_00355A50(Vec *, Vec, f32);
f32 func_0044C3A8(s128);
s128 func_0047DACC(s128, f32);
}

static inline f32 GetZ(Vec v)
{
    Pair high = __builtin_mips5900_pcpyud((Pair)v, (Pair)(s128)0);
    f32 z;
    /* matching device: read the low word of the upper half. */
    asm("sll %0,%1,0" : "=r"(z) : "r"(high));
    return z;
}

static inline void SetVelocity(Actor *actor, s128 flat)
{
    actor->velocity.value = flat;
    actor->velocity.end = flat;
    actor->velocity.start = flat;
    actor->velocity.duration = 0.0f;
    actor->velocity.time = 0.0f;
}

static inline void SetClimb(Actor *actor, f32 y)
{
    actor->climb.value = y;
    actor->climb.end = y;
    actor->climb.start = y;
    actor->climb.duration = 0.0f;
    actor->climb.time = 0.0f;
}

static inline void SetTurn(Actor *actor, f32 angle)
{
    actor->turn.end = angle;
    actor->turn.start = angle;
    actor->turn.duration = 0.0f;
    actor->turn.time = 0.0f;
}

static inline f32 Clamp(f32 v, f32 limit)
{
    return v >? -limit <? limit;
}

static inline Pad *ActivePad(Actor *actor)
{
    if (D_00635470) {
        Pad *pads = D_00649730;
        return pads + 1;
    }
    return actor->pad;
}

extern "C" s32 func_005AEB04(Action *self)
{
    Actor *actor = self->actor;
    if (!func_003439A0(actor, 30)) {
        SetVelocity(actor, func_0047DACC(0, 0.0f));
        SetClimb(actor, func_0044C3A8(0));
        func_0033E2AC(actor, 4);
        return func_0033F318(actor, 6, 0);
    }

    func_00345610(actor, 0.27925265f, 0.25f, 10.0f, 0.1f);
    Pad *pad = ActivePad(actor);
    f32 push = pad->leftLength;
    if (push < 0.2f) {
        SetVelocity(actor, 0);
        SetTurn(actor, actor->turn.value);
    } else {
        Vec direction = pad->left;
        func_00331B0C(&actor->velocity, __builtin_mips5900_vmulf(15, direction, push * 60.0f, direction), 300.0f);
        func_00355A50(&actor->facing, direction, 10.471973f);
    }

    if (pad->rightLength < 0.2f) {
        SetClimb(actor, 0.0f);
    } else {
        f32 limit = 300.0f;
        SetClimb(actor, Clamp(actor->climb.value + GetZ(pad->right) * -12000.0f, limit));
    }
    return 0;
}
