/* matching device: -fno-optimize-sibling-calls keeps the last calls before the shared epilogue. */
#include "common.h"
#include "m2c_ee_packed.h"
#include "random_range.h"

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Track {
    f32 time, duration;
    f32 (*curve)(f32);
    f32 pad;
    f32 current, start, end;
};
struct Control {
    u8 pad[0x40];
    s32 active;
};
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x5C - 0x30];
    f32 height;
    u8 pad60[0xD0 - 0x60];
    s128 offset;
    u8 padE0[0x160 - 0xE0];
    Track roll;
    u8 pad17C[0x300 - 0x17C];
    Control control;
    u8 pad344[0x3D0 - 0x344];
    u8 sound[0x47D - 0x3D0];
    bool invulnerable;
    u8 pad47E[0x838 - 0x47E];
    s32 f838;
    u8 pad83C[4];
    s32 mode;
};
struct Vehicle {
    u8 pad[4];
    Actor *driver;
    u8 pad8[0x38 - 8];
    f32 charge;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Vehicle *vehicle;
    u8 pad30[0x3E - 0x30];
    bool leaning;
    u8 pad3F[0x48 - 0x3F];
    s32 charging, refresh;
    u8 pad50[8];
    f32 angle;
    u8 pad5C[0x68 - 0x5C];
    f32 rate;
    s32 sway;
    u8 pad70[4];
    s32 delay, period;
    u8 pad7C[0xB8 - 0x7C];
    s32 phase;
};
struct State;

extern "C" {
extern f32 game_pictureRate, game_pictureTime;
void PlayerBody_closeGadgetSelect(Actor *);
s32 GroundContact_isInWater(Control *);
void NormalCostume_takeLastGadget(Vehicle *);
State *PlayerJump_create(Actor *, s32, f32, f32);
void PlayerEffects_moveLoop(void *, s128, s32);
void *SwimGauge_get(s32);
void SwimGauge_show(void *, f32);
State *PlayerDieDrown_create(Actor *);
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert the new Y before restoring the upper pair. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

static inline f32 Clamp(f32 v, f32 low, f32 high)
{
    /* matching device: each bound as one instruction, in place. */
    asm("max.s %0,%0,%1" : "+f"(v) : "f"(low));
    asm("min.s %0,%0,%1" : "+f"(v) : "f"(high));
    return v;
}

static inline void Show(f32 charge)
{
    SwimGauge_show(SwimGauge_get(0), charge);
}

/* Changes the charge within 0 and the limit; true once it is used up. */
static inline bool Charge(Action *self, f32 step, f32 limit)
{
    Vehicle *vehicle = self->vehicle;
#ifndef VERSION_SCPS_15096
    if (vehicle->driver->invulnerable)
        return false;
#endif
    f32 charge = Clamp(vehicle->charge + step, 0.0f, limit);
    vehicle->charge = charge;
    Show(charge);
    return self->vehicle->charge <= 0.0f;
}

static inline s32 Turning(Action *self)
{
    return (u32)(self->phase - 2) < 2;
}

/* Sways the vehicle, drains or fills its charge and refreshes the charge display. */
extern "C" State *PlayerSwimming_updateAir(Action *self)
{
    Actor *actor = self->actor;
    PlayerBody_closeGadgetSelect(actor);
    actor->f838 = 0;
    /* matching device: form the control pointer before the direct test of its flag. */
    Control *control = &actor->control;
    if (!actor->control.active || !GroundContact_isInWater(control)) {
        NormalCostume_takeLastGadget(self->vehicle);
        return PlayerJump_create(self->actor, 2, 0.0f, 0.0f);
    }
    actor->offset = m2c_ee_vec4_bits(0.0f, 6.0f, 0.0f, 0.0f);
    if (--self->sway <= 0) {
        self->rate = randomRange(-5.0f, 5.0f);
        s32 longest = 100;
        if (Turning(self)) {
            self->rate *= 2.0f;
            longest = 30;
        }
        self->sway = (s32)randomUpTo((f32)longest) + 20;
    }
    self->angle += self->rate * game_pictureTime;
    self->rate = (self->rate + self->angle * -0.5f) * 0.98f;
    if (self->leaning && Turning(self)) {
        f32 roll = self->angle * -0.0872664526f;
        actor->roll.current = roll;
        actor->roll.end = roll;
        actor->roll.start = roll;
        actor->roll.duration = 0.0f;
        actor->roll.time = 0.0f;
    }
    PlayerEffects_moveLoop(actor->sound, SetY(actor->position, actor->height), 0);

    bool boosting = actor->mode == 11 || actor->mode == 31;
    if (self->charging > 0) {
        Charge(self, game_pictureTime * 1.5000149f, 1.0f);
        self->charging--;
    } else if (!boosting || self->vehicle->charge < 1.0f) {
        self->refresh = (s32)(game_pictureRate * 45.4999962f * 0.016666666f);
        f32 time = 1.0f;
        if (!boosting)
            time = -15.0f;
        if (Charge(self, game_pictureTime / time, 1.0f))
            return PlayerDieDrown_create(actor);
    }
    if (--self->refresh > 0)
        Show(self->vehicle->charge);
    self->delay--;
    self->period--;
    return 0;
}
