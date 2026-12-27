#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

typedef f32 (*Curve)(f32);

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline f32 Min(f32 a, f32 b)
{
    f32 result;
    /* matching device: the minimum is computed even when one side is a constant. */
    asm("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

/* A value moving from one bound to another over time. */
struct Tween {
    f32 time, duration;
    Curve curve;
    s32 unk0C;
    f32 value, from, to;
};

/* Tuning values of the camera; only the ones with a known use are named. */
struct Settings {
    f32 focusRate;
    f32 unk04, unk08;
    f32 eyeRate;
    f32 unk10, unk14, unk18, distance, unk20;
    f32 roll, rollTime;
    f32 unk2C[15];
};

/* Class and method names are inferred from the call order. */
struct State {
    virtual s32 active();
    virtual void f1();
    virtual void cancel();
};

struct StateList {
    virtual void f0();
    virtual void f1();
    virtual State *find(s128 name);
};

struct Actor;

struct Body {
    u8 pad00[0x40];
    Actor *actor;
};

struct Camera {
    u8 pad000[0x94];
    Body *body;
    u8 pad098[0x100 - 0x98];
    u8 eyeTrack[0xC0];
    u8 focusTrack[0x98];
    Tween roll;
    u8 pad274[0x2A4 - 0x274];
    Settings settings, defaults;
    u8 pad374[0x430 - 0x374];
    Tween turn, tilt;
    u8 pad468[0x4DC - 0x468];
    s32 frames;
};

extern "C" {
extern f32 game_pictureTime;
extern StateList *currentPlayer;
extern s128 D_007093D0; /* "main_player" */
Camera *cameras_getCurrent(void);
State *Camera_getActiveRequest(Camera *);
s32 costumeMenu_isOpen(void);
void FirstPersonHelp_show(void *, s32);
void PlayerCamera_adjustToPlayerState(Camera *);
void PlayerCamera_readZoomInput(Camera *);
void PlayerCamera_readTurnInput(Camera *);
void PlayerCamera_updateGoals(Camera *);
s128 PlayerCamera_getTurnDirection(Camera *);
void PlayerCamera_turnTo(Camera *, s128, Curve, f32);
void PlayerCamera_updateEye(Camera *);
void camera_playZoomUpSound(void);
Camera *radarCamera_find(void);
f32 easeInOutEarly(f32);
void PointTween_start(void *, s128, Curve, f32);
f32 AngleTween_update(Tween *);
s32 PlayerBody_hasInput(Actor *, s32);
void *FirstPersonHelp_get(s32);
f32 easeLinear(f32);
f32 easeOut(f32);

/* One frame of the player camera. */
void PlayerCamera_moveView(Camera *self)
{
    bool current = self == radarCamera_find();
    self->settings = self->defaults;

    State *state = Camera_getActiveRequest(self);
    if (state && (u8)state->active())
        state->cancel();

    MainPlayerPart *mainPlayer = (MainPlayerPart *)currentPlayer->find(D_007093D0);
    if (mainPlayer && !(u8)mainPlayer->isHeld())
        PlayerCamera_readTurnInput(self);

    if (PlayerBody_hasInput(self->body->actor, 0x19)) {
        if (cameras_getCurrent() == self && !costumeMenu_isOpen()) {
            camera_playZoomUpSound();
            PlayerCamera_turnTo(self, PlayerCamera_getTurnDirection(self), easeInOutEarly, 0.65f);
        } else if (!current) {
            FirstPersonHelp_show(FirstPersonHelp_get(0), 0);
        }
    }

    f32 zero = 0.0f;
    AngleTween_update(&self->turn);
    AngleTween_update(&self->tilt);
    PointTween_start(self->focusTrack, MakeVec4(zero, self->settings.focusRate, zero, zero), easeLinear,
                  game_pictureTime * 30.0f);
    PointTween_start(self->eyeTrack, MakeVec4(zero, self->settings.eyeRate, zero, zero), easeLinear,
                  game_pictureTime * 30.0f);

    f32 duration = self->settings.rollTime;
    self->roll.time = zero;
    self->roll.to = self->settings.roll;
    self->roll.from = self->roll.value;
    self->roll.duration = duration;
    self->roll.time = Min(zero, duration);
    self->roll.curve = easeOut;

    PlayerCamera_updateGoals(self);
    PlayerCamera_updateEye(self);
    if (current)
        PlayerCamera_readZoomInput(self);
    else
        PlayerCamera_adjustToPlayerState(self);
    self->frames++;
}
}
