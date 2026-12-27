#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* The compiler needs a named value when a vector is read as 128 bits. */
static inline s128 Q(Vec v) { return (s128)v; }

static inline f32 GetX(s128 v)
{
    f32 x;
    /* matching device: extract the low vector word with EE sign extension. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 GetX(Vec v)
{
    f32 x;
    /* matching device: the same for a value held in the vector unit. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 GetY(s128 v) { return GetX(m2c_ee_prot3w(v)); }
static inline f32 GetZ(s128 v) { return GetX(m2c_ee_pcpyud(v, 0)); }

static inline s128 SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the scalar into y while preserving x. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline s128 Sub(s128 a, s128 b) { return Q(__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a)); }

static inline Vec Dot(s128 a, s128 b)
{
    Vec v = __builtin_mips5900_vmul(15, (Vec)a, (Vec)b, (Vec)a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    return v;
}

static inline f32 Length(s128 v) { return __builtin_sqrtf(GetX(Dot(v, v))); }

static inline s128 Normalize(s128 v)
{
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, Dot(v, v), 1));
    return Q(__builtin_mips5900_vmulf(15, (Vec)v, inverse, (Vec)v));
}

typedef f32 (*Curve)(f32);

/* A value moving from one bound to another over time. */
struct Tween {
    f32 time, duration;
    Curve curve;
    f32 value, from, to;
};

struct VecTween {
    f32 time, duration;
    Curve curve;
    s32 unk0C;
    s128 value, from, to;
};

/* A point stored as its ground position and its height. */
struct Point {
    VecTween ground;
    Tween height;
    u8 pad58[8];
};

struct AngleTween {
    f32 time, duration;
    Curve curve;
    s32 unk0C;
    f32 value, from, to;
};

/* The tracks of a camera rig, in the order they are stored; names are inferred from this function. */
struct Rig {
    Point focusOffset, focus;
    Point eyeOffset, eye;
    AngleTween yaw, pitch;
    u8 pad1B8[0x1D4 - 0x1B8];
    Tween distance;
    u8 pad1EC[0x220 - 0x1EC];
    f32 distanceLimit;
};

extern "C" {
s128 cameras_getEye(void);
s128 cameras_getTarget(void);
f32 playerCamera_angleOf(f32, f32);
f32 simd_getY(s128);

/* Starts the rig from the current view, with `target` as the point to orbit. */
void FollowCamera_takeCurrentView(Rig *self, s128 target, bool pitch)
{
    f32 zero = 0.0f;
    s128 eye = cameras_getTarget();
    s128 eyeOffset = Sub(eye, SetY(self->eye.ground.value, self->eye.height.value));
    s128 focus = cameras_getEye();

    s128 ground = SetY(eyeOffset, zero);
    f32 height = GetY(eyeOffset);
    self->eyeOffset.ground.value = ground;
    self->eyeOffset.ground.to = ground;
    self->eyeOffset.ground.duration = zero;
    self->eyeOffset.ground.time = zero;
    self->eyeOffset.ground.from = ground;
    self->eyeOffset.height.value = height;
    self->eyeOffset.height.to = height;
    self->eyeOffset.height.duration = zero;
    self->eyeOffset.height.time = zero;
    self->eyeOffset.height.from = height;

    s128 focusOffset = Sub(focus, SetY(self->focus.ground.value, self->focus.height.value));
    s128 focusGround = SetY(focusOffset, zero);
    self->focusOffset.ground.value = focusGround;
    self->focusOffset.ground.to = focusGround;
    self->focusOffset.ground.duration = zero;
    self->focusOffset.ground.time = zero;
    self->focusOffset.ground.from = focusGround;
    f32 focusHeight = simd_getY(focusOffset);
    self->focusOffset.height.value = focusHeight;
    self->focusOffset.height.to = focusHeight;
    self->focusOffset.height.duration = zero;
    self->focusOffset.height.time = zero;
    self->focusOffset.height.from = focusHeight;

    s128 line = SetY(Sub(target, focusOffset), zero);
    s128 direction = Normalize(line);
    f32 angle = playerCamera_angleOf(GetZ(direction), GetX(direction));
    self->yaw.value = angle;
    self->yaw.to = angle;
    self->yaw.duration = zero;
    self->yaw.time = zero;
    self->yaw.from = angle;

    if (pitch) {
        s128 delta = Sub(Sub(target, SetY(self->focus.ground.value, self->focus.height.value)), focusOffset);
        angle = playerCamera_angleOf(Length(SetY(delta, zero)), -GetY(delta));
        self->pitch.value = angle;
        self->pitch.to = angle;
        self->pitch.duration = zero;
        self->pitch.time = zero;
        self->pitch.from = angle;
    }

    f32 distance = Length(line) <? self->distanceLimit;
    self->distance.value = distance;
    self->distance.to = distance;
    self->distance.duration = zero;
    self->distance.time = zero;
    self->distance.from = distance;
}
}
