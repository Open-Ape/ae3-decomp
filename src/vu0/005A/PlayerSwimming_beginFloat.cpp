#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins. */
extern "C" void Octaword_fromText(struct Name *, const char *);

namespace {
/* Layout inferred from the motion track, name and effect calls. */
typedef float Vec __attribute__((vector_size(16)));
struct Actor {
    u8 pad[0xE0];
    Vec facing;
    u8 padF0[0x70];
    f32 start, duration;
    f32 (*curve)(f32);
    f32 pad16C, current, initial, end;
    u8 pad17C[0x210 - 0x17C];
    s128 velocity;
    u8 pad220[0x2C];
    f32 height;
    u8 pad250[0x98];
    u8 controller[0x5C];
    f32 surface;
    u8 pad348[0x460 - 0x348];
    f32 scale;
    u8 pad464[0x28];
    s32 flags;
    u8 pad490[0x540 - 0x490];
    Vec position;
    u8 pad550[0x840 - 0x550];
    s32 mode;
    u8 pad844[0x74];
    s32 count;
};
struct State { s32 (*handler)(); s32 adjustment; };
/* Returned in memory because of its copy constructor. */
struct Handle {
    u8 data[4];
    Handle() {}
    Handle(const Handle &other) { *this = other; }
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[12];
    State next;
    u8 pad38[6];
    u8 still;
    u8 pad3F[5];
    s32 stroke;
    u8 pad48[12];
    f32 blend;
    u8 pad58[0x60];
    s32 clip;
    Handle ripple;
};
struct Clip { s128 data[3]; };
struct Motion;

/* matching device: compute the minimum of two constants at run time. */
static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
}

struct Name {
    s128 key[2];
    Name(const char *text) { Octaword_fromText(this, text); }
};

extern "C" {
extern const State PlayerSwimming_Step_Float;
extern const char D_0070F730[], D_0070F740[];
void PlayerFace_setMood(void *, s32);
f32 easeInOutEarly(f32);
f32 PlayerBody_getLeftLength(Actor *);
s32 playerMotion_makeWhole(Clip *, const char *);
Motion *PlayerBody_getMotionPlayer(Actor *);
void *MotionPlayer_queueMotion(Motion *, Clip *, s32, f32);
void PlayerSwimming_updateMotion(Action *);
s32 EffectHandle_isAlive(Handle *);
s128 Vector_withHeight(s128, f32);
s128 simd_Vector_make(f32, f32, f32, f32);
Handle effects_playScaled(const Name &, s128, s128);
void PlayerSwimming_setMotorSound(Action *, u8);
s32 PlayerState_updateAll(Action *);

/* Starts the ripple at the water surface, ahead of the actor and led by its velocity. */
static inline Handle StartRipple(Action *self, const Name &name)
{
    Actor *actor = self->actor;
    Vec ahead = __builtin_mips5900_vmulf(15, actor->facing, 2.0f, actor->facing);
    Vec point = __builtin_mips5900_vadd(15, actor->position, ahead, ahead);
    f32 height = actor->height;
    Vec drift = (Vec)Vector_withHeight(actor->velocity, height);
    drift = __builtin_mips5900_vmulf(15, drift, actor->scale, drift);
    drift = __builtin_mips5900_vmulf(15, drift, 4.0f, drift);
    point = __builtin_mips5900_vadd(15, point, drift, point);
    s128 position = Vector_withHeight((s128)point, actor->surface);
    return effects_playScaled(name, position, simd_Vector_make(2.0f, 2.0f, 2.0f, 0.0f));
}

/* Step in which floating at the surface begins: float motion and the ripple in front of the player. */
s32 PlayerSwimming_beginFloat(Action *self)
{
    Clip clip;
    Actor *actor = self->actor;
    actor->flags = 0x1870;
    actor->mode = 11;
    actor->count = 1;
    PlayerFace_setMood(actor->controller, 0);
    self->blend = 0.0f;
    f32 end = self->blend;
    f32 initial = actor->current;
    actor->curve = easeInOutEarly;
    actor->initial = initial;
    actor->end = end;
    actor->duration = 0.3f;
    actor->start = Min(end, 0.3f);
    self->still = PlayerBody_getLeftLength(actor) == end;
    if (self->clip == 0) {
        playerMotion_makeWhole(&clip, D_0070F730);
        MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(actor), &clip, 0, 0.5f);
    } else {
        PlayerSwimming_updateMotion(self);
    }
    if (!EffectHandle_isAlive(&self->ripple))
        self->ripple = StartRipple(self, D_0070F740);
    self->stroke = 0;
    PlayerSwimming_setMotorSound(self, 0);
    __builtin_memcpy(&self->next, &PlayerSwimming_Step_Float, sizeof(State));
    return PlayerState_updateAll(self);
}
}
