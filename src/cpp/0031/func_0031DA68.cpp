#include "m2c_ee_packed.h"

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
extern f32 D_00635488;
extern StateList *D_00697CF0;
extern s128 D_007093D0;
Camera *func_0020BA94(void);
State *func_0020B754(Camera *);
s32 func_00292DDC(void);
void func_002B3DF0(void *, s32);
void func_0031DD08(Camera *);
void func_0031DF40(Camera *);
void func_0031E250(Camera *);
void func_0031E360(Camera *);
s128 func_0031F900(Camera *);
void func_0031F994(Camera *, s128, Curve, f32);
void func_0031FA24(Camera *);
void func_003215B4(void);
Camera *func_0032180C(void);
f32 func_003317FC(f32);
void func_00331C0C(void *, s128, Curve, f32);
f32 func_00332060(Tween *);
s32 func_003439A0(Actor *, s32);
void *func_004F05E8(s32);
f32 func_0057F63C(f32);
f32 func_0057F64C(f32);

/* One frame of the player camera. */
void func_0031DA68(Camera *self)
{
    bool current = self == func_0032180C();
    self->settings = self->defaults;

    State *state = func_0020B754(self);
    if (state && (u8)state->active())
        state->cancel();

    state = D_00697CF0->find(D_007093D0);
    if (state && !(u8)state->active())
        func_0031E250(self);

    if (func_003439A0(self->body->actor, 0x19)) {
        if (func_0020BA94() == self && !func_00292DDC()) {
            func_003215B4();
            func_0031F994(self, func_0031F900(self), func_003317FC, 0.65f);
        } else if (!current) {
            func_002B3DF0(func_004F05E8(0), 0);
        }
    }

    f32 zero = 0.0f;
    func_00332060(&self->turn);
    func_00332060(&self->tilt);
    func_00331C0C(self->focusTrack, MakeVec4(zero, self->settings.focusRate, zero, zero), func_0057F63C,
                  D_00635488 * 30.0f);
    func_00331C0C(self->eyeTrack, MakeVec4(zero, self->settings.eyeRate, zero, zero), func_0057F63C,
                  D_00635488 * 30.0f);

    f32 duration = self->settings.rollTime;
    self->roll.time = zero;
    self->roll.to = self->settings.roll;
    self->roll.from = self->roll.value;
    self->roll.duration = duration;
    self->roll.time = Min(zero, duration);
    self->roll.curve = func_0057F64C;

    func_0031E360(self);
    func_0031FA24(self);
    if (current)
        func_0031DF40(self);
    else
        func_0031DD08(self);
    self->frames++;
}
}
