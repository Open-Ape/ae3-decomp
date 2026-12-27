/* Per-frame choice of a camera's automatic turn: it follows the target's heading, faster when the target moves out of
   the front range, and swings behind a target that has stood still for a while. */
#include "common.h"

typedef f32 (*Curve)(f32);

/* Layouts are shared with PlayerCamera_updateLookAt and FollowCamera_takeCurrentView; names are inferred. A value moves from one bound to another
   over time. */
struct Tween {
    f32 time, duration;
    Curve curve;
    f32 value, from, to;
};
struct AngleTween {
    f32 time, duration;
    Curve curve;
    s32 unk0C;
    f32 value, from, to;
};
struct Camera {
    u8 pad0[0x220];
    AngleTween yaw, pitch;
    u8 pad258[0x2BC - 0x258];
    u32 flags;
    u8 pad2C0[0x14];
    f32 delay;
    u8 pad2D8[4];
    f32 frontTime, backTime, sideTime;
    f32 frontAngle, backAngle;
    u8 pad2F0[0x3F0 - 0x2F0];
    f32 facing;
    u8 pad3F4[0xC];
    f32 moving, idle;
    u8 pad408[0x18];
    bool locked;
    u8 pad421[0x468 - 0x421];
    Tween turnTime, turnBias;
    Tween side, forward;
    u8 pad4C8[0x11];
    bool settling;
};

extern "C" {
extern f32 D_00741940;
f32 PlayerCamera_getYawFromTarget(Camera *, f32);
f32 fastCos(f32);
f32 easeInOut(f32);
f32 easeLinear(f32);
f32 easeIn(f32);
f32 easeBump(f32);
}

static inline f32 smaller(f32 a, f32 b)
{
    f32 r;
    /* matching device: fixed operand order for min.s. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 absolute(f32 x)
{
    /* matching device: take the absolute value in one floating point instruction. */
    asm("abs.s %0,%1" : "=f"(x) : "f"(x));
    return x;
}

/* matching device: a macro stores straight into the members, and the two locals fix the order of the loads. */
#define SET_TWEEN(tween, fn, target, length) \
    do { \
        (tween).time = 0.0f; \
        f32 now = (tween).value; \
        (tween).from = now; \
        (tween).to = target; \
        (tween).duration = length; \
        f32 start = smaller(0.0f, length); \
        (tween).time = start; \
        (tween).curve = fn; \
    } while (0)
#define HOLD(tween, target) \
    do { \
        (tween).value = target; \
        (tween).to = target; \
        (tween).from = target; \
        (tween).duration = 0.0f; \
        (tween).time = 0.0f; \
    } while (0)
#define STOP(tween) \
    do { \
        (tween).from = (tween).to = (tween).value; \
        (tween).duration = 0.0f; \
        (tween).time = 0.0f; \
    } while (0)

#define TURN_IN(length) \
    do { \
        f32 time = length; \
        if (self->turnTime.to != time) \
            SET_TWEEN(self->turnTime, easeIn, time, 0.25f); \
    } while (0)

extern "C" void PlayerCamera_followTargetYaw(Camera *self)
{
    if (self->locked || !(self->flags & 0x80))
        return;
    if (self->moving == 0.0f) {
        if (self->delay == 0.0f || self->facing < D_00741940 || self->idle < self->delay) {
            STOP(self->yaw);
            HOLD(self->turnTime, 100.0f);
            HOLD(self->turnBias, 100.0f);
            STOP(self->pitch);
            return;
        }
        if (!self->settling) {
            /* matching device: the shared times are named so that they are loaded before the first store. */
            f32 brief = 1.2f;
            f32 slow = 3.0f;
            f32 longest = 9.0f;
            f32 middle = 2.0f;
            self->turnTime.value = longest;
            SET_TWEEN(self->turnTime, easeLinear, 1.5f, brief);
            self->turnBias.value = 0.0f;
            SET_TWEEN(self->turnBias, easeBump, -2.5f, brief);
            SET_TWEEN(self->pitch, easeInOut, 0.0f, middle);
            SET_TWEEN(self->side, easeInOut, 0.0f, slow);
            SET_TWEEN(self->forward, easeInOut, 4.5f, slow);
            self->settling = true;
        }
        f32 heading = PlayerCamera_getYawFromTarget(self, 0.0f);
        f32 time = self->turnTime.value + self->turnBias.value;
        SET_TWEEN(self->yaw, easeLinear, heading, time);
    } else {
        self->settling = false;
        f32 front = fastCos(self->frontAngle * 0.01745329f);
        f32 back = -fastCos(self->backAngle * 0.01745329f);
        HOLD(self->turnBias, 0.0f);
        if (self->facing < back)
            TURN_IN(self->backTime);
        else if (front < self->facing)
            TURN_IN(self->frontTime);
        else
            TURN_IN(self->sideTime);
        f32 heading = PlayerCamera_getYawFromTarget(self, 0.0f);
        f32 change = absolute(heading - self->pitch.to);
        SET_TWEEN(self->yaw, easeLinear, heading, self->turnTime.value);
        if (0.01745329f < change)
            SET_TWEEN(self->pitch, easeLinear, 0.0f, 0.5f);
    }
}
