#include "common.h"

typedef f32 (*Curve)(f32);

/* A value moving from one bound to another over time. */
struct AngleTween {
    f32 time, duration;
    Curve curve;
    s32 unk0C;
    f32 value, from, to;
};

struct Tween {
    f32 time, duration;
    Curve curve;
    f32 value, from, to;
};

/* Field names below are inferred from how this function uses them. */
struct Actor {
    u8 pad000[0x47B];
    u8 locked;
    u8 pad47C[0x840 - 0x47C];
    s32 mode;
    u8 pad844[0x851 - 0x844];
    u8 airborne;
    u8 pad852[0x914 - 0x852];
    f32 speed;
};

struct Body {
    u8 pad00[0x40];
    Actor *actor;
};

struct Camera {
    u8 pad000[0x94];
    Body *body;
    u8 pad098[0x23C - 0x98];
    AngleTween pitch;
    u8 pad258[0x28C - 0x258];
    Tween zoom;
    u8 pad2A4[0x400 - 0x2A4];
    f32 moving, resting;
    u8 pad408[0x430 - 0x408];
    f32 track;
    u8 pad434[0x4D9 - 0x434];
    bool anchored;
};

static inline f32 Min(f32 a, f32 b)
{
    f32 result;
    /* matching device: the minimum is computed even when one side is a constant. */
    asm("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

extern "C" {
void PlayerCameraBase_setAnchored(Camera *, bool);
/* matching device: declared without its actor argument, which is already in a0 at the call. */
s32 getGenie(void);
f32 Tween_getPart(f32 *, f32);
s32 rcCar_getCar(void);
f32 PlayerBody_getLeftLength(Actor *);
f32 PlayerBody_getRightLength(Actor *);
s32 PlayerBody_isOnWater(Actor *);
s32 PlayerBody_drivesCar(Actor *);
f32 easeOut(f32);

static inline bool Busy(Camera *self)
{
    return rcCar_getCar() && PlayerBody_drivesCar(self->body->actor);
}

static inline bool Between(f32 t, f32 low, f32 high)
{
    return low < t && t < high;
}

/* Updates the anchor state, clears the zoom and starts or limits the pitch change of the player camera. */
void PlayerCamera_adjustToPlayerState(Camera *self)
{
    if (!self->body)
        return;
    Actor *actor = self->body->actor;
    if (!actor->locked) {
        if (Busy(self) || getGenie()) {
            if (PlayerBody_getRightLength(actor) > 0.0f) {
                PlayerCameraBase_setAnchored(self, false);
                self->resting = 0.0f;
                self->anchored = false;
                self->moving = 1000.0f;
            } else if (Between(Tween_getPart(&self->track, self->track), 0.0f, 1.0f)) {
                PlayerCameraBase_setAnchored(self, true);
            }
        }
    }
    if (PlayerBody_getLeftLength(actor) < 0.5f && actor->speed > 0.0f) {
        self->moving = 0.0f;
        self->anchored = false;
        self->resting = 0.001f;
    }
    f32 none = 0.0f;
    self->zoom.value = none;
    self->zoom.to = none;
    self->zoom.from = none;
    self->zoom.duration = none;
    self->zoom.time = none;
    bool low = false;
    if (actor->mode == 7 || actor->mode == 10)
        low = true;
    s32 falling = PlayerBody_isOnWater(actor);
    if (actor->airborne) {
        f32 from = self->pitch.value;
        f32 to = 0.0f;
        if (from < to) {
            self->pitch.time = to;
            self->pitch.to = to;
            self->pitch.curve = easeOut;
            self->pitch.from = from;
            self->pitch.duration = 0.02f;
            self->pitch.time = Min(to, self->pitch.duration);
        }
    } else {
        f32 limit;
        if (falling) {
            limit = low ? 0.0f : -0.3490658f;
        } else {
            if (!low)
                return;
            limit = -0.3490658f;
        }
        if (self->pitch.value < limit) {
            self->pitch.time = 0.0f;
            self->pitch.value = limit;
            self->pitch.to = limit;
            self->pitch.duration = 0.0f;
            self->pitch.from = limit;
        }
    }
}
}
