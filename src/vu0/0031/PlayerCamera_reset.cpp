#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef f32 (*Curve)(f32);

static inline s128 SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the scalar into y while preserving x. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline s128 SetW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

/* A value moving from one bound to another over time. */
struct Tween {
    f32 time, duration;
    Curve curve;
    f32 value, from, to;
};

/* The same with one more word after the curve. */
struct AngleTween {
    f32 time, duration;
    Curve curve;
    s32 unk0C;
    f32 value, from, to;
};

struct VecTween {
    f32 time, duration;
    Curve curve;
    s32 unk0C;
    s128 value, from, to;
};

/* Tuning values of the camera; only the ones with a known use are named. */
struct Settings {
    f32 focusRate;
    f32 unk04, unk08;
    f32 eyeRate;
    f32 unk10, unk14;
    s32 unk18;
    f32 distance;
    f32 unk20, unk24, unk28, unk2C;
    f32 unk30, unk34, unk38, unk3C, unk40, unk44, unk48, unk4C;
    f32 unk50, unk54, unk58, unk5C, unk60, unk64;
};

struct Camera {
    u8 pad000[0x30];
    s128 eye, focus;
    u8 pad050[0xA0 - 0x50];
    VecTween eyeGround;
    Tween eyeHeight;
    u8 pad0F8[0x140 - 0xF8];
    Tween eyeRate;
    u8 pad158[0x160 - 0x158];
    VecTween focusGround;
    Tween focusHeight;
    u8 pad1B8[0x200 - 0x1B8];
    Tween focusRate;
    u8 pad218[0x220 - 0x218];
    AngleTween yaw;
    u8 pad23C[0x274 - 0x23C];
    Tween distance;
    u8 pad28C[0x2A4 - 0x28C];
    Settings settings, defaults;
    u8 pad374[0x3B0 - 0x374];
    s128 position, facing;
    u8 pad3D0[0x4EC - 0x3D0];
    bool reset;
};

extern "C" {
void PlayerCameraBase_resetTargetMovement(Camera *);
f32 PlayerCamera_getYawFromTarget(Camera *, f32);
f32 simd_getY(s128);
void *memset(void *, int, unsigned int);

/* Puts the camera back at its target; `restore` also resets the tuning values to their defaults. */
void PlayerCamera_reset(Camera *self, bool restore)
{
    PlayerCameraBase_resetTargetMovement(self);
    if (restore) {
        memset(&self->defaults, 0, sizeof(self->defaults));
        /* matching device: values used more than once are shared, and the statements follow the retail store order. */
        f32 far = 20.0f, one = 1.0f, two = 2.0f, middle = 15.0f, third = 0.33f, near = 10.0f;
        self->defaults.focusRate = 16.0f;
        self->defaults.unk18 = -1;
        self->defaults.unk08 = one;
        self->defaults.unk20 = two;
        self->defaults.unk34 = two;
        self->defaults.unk44 = middle;
        self->defaults.unk30 = third;
        self->defaults.unk04 = 0.15f;
        self->defaults.unk48 = middle;
        self->defaults.eyeRate = 27.0f;
        self->defaults.unk10 = 0.3f;
        self->defaults.unk38 = near;
        self->defaults.unk14 = 0.2f;
        self->defaults.unk50 = third;
        self->defaults.unk3C = far;
        self->defaults.unk4C = far;
        self->defaults.unk54 = near;
        self->defaults.distance = 55.0f;
        self->defaults.unk40 = 1.8f;
        self->defaults.unk58 = far;
        self->defaults.unk64 = one;
        self->defaults.unk5C = 60.0f;
        self->defaults.unk60 = 40.0f;
        self->settings = self->defaults;
    }

    f32 distance = self->settings.distance;
    f32 focusRate = self->settings.focusRate;
    Vec front = (Vec)self->facing;
    f32 eyeRate = self->settings.eyeRate;
    Vec position = (Vec)self->position;
    Vec back = __builtin_mips5900_vmulf(15, front, distance, front);
    self->focusRate.value = focusRate;
    self->focusRate.duration = 0.0f;
    self->focusRate.to = focusRate;
    self->focusRate.from = focusRate;
    self->focusRate.time = 0.0f;
    self->eyeRate.duration = 0.0f;
    self->eyeRate.value = eyeRate;
    self->eyeRate.time = 0.0f;
    self->eyeRate.to = eyeRate;
    self->distance.to = distance;
    self->distance.duration = 0.0f;
    self->eyeRate.from = eyeRate;
    self->distance.time = 0.0f;
    self->distance.from = distance;
    self->distance.value = distance;
    self->focus = (s128)position;
    self->eye = (s128)__builtin_mips5900_vsub(15, position, back, back);
    f32 zero = 0.0f;
    f32 yaw = PlayerCamera_getYawFromTarget(self, zero);
    self->yaw.duration = zero;
    self->yaw.value = yaw;
    s128 point = SetW(self->focus, 1.0f);
    s128 ground = SetY(point, zero);
    self->yaw.to = yaw;
    self->yaw.from = yaw;
    self->yaw.time = zero;
    self->reset = true;
    self->focusGround.value = ground;
    self->focusGround.to = ground;
    self->focusGround.duration = zero;
    self->focusGround.from = ground;
    self->focusGround.time = zero;
    f32 height = simd_getY(point);
    self->focusHeight.value = height;
    self->focusHeight.to = height;
    point = SetW(self->eye, 1.0f);
    ground = SetY(point, zero);
    self->focusHeight.duration = zero;
    self->focusHeight.time = zero;
    self->focusHeight.from = height;
    self->eyeGround.value = ground;
    self->eyeGround.to = ground;
    self->eyeGround.duration = zero;
    self->eyeGround.time = zero;
    self->eyeGround.from = ground;
    height = simd_getY(point);
    self->eyeHeight.duration = zero;
    self->eyeHeight.value = height;
    self->eyeHeight.time = zero;
    self->eyeHeight.to = height;
    self->eyeHeight.from = height;
}
}
