#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins. */
namespace {
/* Layout inferred from the steering, the speed track and the water jet handles. */
typedef float Vec __attribute__((vector_size(16)));
struct Track { s32 time, duration; f32 (*curve)(f32); f32 padC, current, from, to; };
struct Actor {
    u8 pad[0xE0];
    s128 facing;
    Track speed;
    u8 pad10C[0x3D0 - 0x10C];
    u8 sound[4];
};
struct Handle { u8 data[4]; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[0x3C];
    f32 turnRate, lean;
    u8 pad68[0xC4 - 0x68];
    Handle jets[2];
    u8 padCC[4];
    Vec jetPositions[2];
};
struct Effect { u8 pad[12]; Vec *position; };

/* matching device: the EE minimum and maximum in this form keep their register order. */
static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 Max(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 Clamp(f32 v, f32 low, f32 high)
{
    return Min(Max(v, low), high);
}

static inline f32 GetX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 GetY(Vec v)
{
    return GetX((Vec)m2c_ee_prot3w((s128)v));
}

static inline f32 Dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return GetX(__builtin_mips5900_vaddbc(15, d, d, 4, d));
}

static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}
}

extern "C" {
extern const char D_0070F900[];
s32 PlayerBody_hasInput(Actor *, s32);
s128 PlayerBody_getLeftDirection(Actor *);
void PlayerBody_turnToLeft(Actor *, f32);
void PlayerBody_accelerate(Actor *, f32, f32);
void PlayerBody_lean(Actor *, f32, f32, f32, f32);
s32 EffectHandle_isAlive(Handle *);
void PlayerEffects_playAtJoint(void *, Handle *, s32, const char *, f32);
Effect *EffectHandle_following(Handle *);
void PlayerBody_slowDown(Actor *, f32);
void EffectHandle_stop(Handle *, s32);
void PlayerSwimming_setMotorSound(Action *, s32);

/* Steers towards the stick direction and runs the two water jets while the actor swims. */
void PlayerSwimming_move(Action *self, f32 speed)
{
    bool turning = false;
    Actor *actor = self->actor;
    s32 moving = PlayerBody_hasInput(actor, 2);
    if (moving) {
        s128 facing = actor->facing;
        s128 direction = PlayerBody_getLeftDirection(actor);
        f32 turn = 1.0f - Max(Dot((Vec)facing, (Vec)direction), 0.0f);
        if (turn > 0.15f) {
            if (GetY(Cross((Vec)facing, (Vec)direction)) < 0.0f)
                turn = -turn;
            turning = true;
            self->lean += (Clamp(turn, -1.0f, 1.0f) - self->lean) * 0.08f;
        } else {
            self->lean *= 0.2f;
        }
        f32 target = turning ? 6.2831845f : 0.5235987f;
        f32 blend = turning ? 0.1f : 0.8f;
        self->turnRate += (target - self->turnRate) * blend;
        PlayerBody_turnToLeft(actor, self->turnRate);
        PlayerBody_accelerate(actor, 4.2f, speed);
        PlayerBody_lean(actor, 0.8726645f, 0.5f, 0.0f, 0.5f);
        for (s32 i = 0; i < 2; ++i) {
            s32 slot = 7;
            if (i)
                slot = 8;
            if (!EffectHandle_isAlive(&self->jets[i])) {
                PlayerEffects_playAtJoint(self->actor->sound, &self->jets[i], slot, D_0070F900, 1.0f);
                Effect *effect = EffectHandle_following(&self->jets[i]);
                Vec *position = &self->jetPositions[i];
                if (position)
                    effect->position = position;
            }
        }
    } else {
        PlayerBody_slowDown(actor, 0.96f);
        actor->speed.from = actor->speed.to = actor->speed.current;
        actor->speed.time = actor->speed.duration = 0;
        for (s32 i = 0; i < 2; ++i)
            EffectHandle_stop(&self->jets[i], 1);
    }
    PlayerSwimming_setMotorSound(self, moving);
    if (!turning)
        self->lean *= 0.9f;
}
}
