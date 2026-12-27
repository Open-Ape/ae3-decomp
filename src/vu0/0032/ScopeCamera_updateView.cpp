/* Per-frame update of a camera that orbits its target: it holds a fixed eye while the target is locked, blends out
   of the previous view, or swings around the target at the current angles. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

typedef f32 (*Curve)(f32);

/* Layouts are shared with FollowCamera_takeCurrentView; names are inferred. A value moves from one bound to another over time. */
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
struct Rig {
    Point focus, focusOffset;
    Point eye, eyeOffset;
    AngleTween yaw, pitch, roll;
    Tween distance, swing;
};
struct Matrix {
    s128 x, y, z, w;
    Matrix();
    Matrix(const Matrix &);
};
struct Subject {
    u8 pad0[0x30];
    s128 position;
};
struct Target {
    struct Table {
        u8 pad0[8];
        s128 (*position)(Target *);
    } *table;
};
struct Owner {
    u8 pad0[0x40];
    void *action;
};
struct Camera {
    u8 pad0[0x30];
    s128 focus, eye;
    u8 pad50[0x3C];
    Target *target;
    u8 pad90[4];
    Owner *owner;
    u8 pad98[8];
    Rig rig;
    u8 pad2B0[0x42C - 0x2B0];
    f32 lift;
    bool released;
    u8 pad431[7];
    Tween blend;
    s128 previousEye;
};

extern "C" {
f32 AngleTween_update(AngleTween *);
f32 Tween_update(Tween *);
f32 Tween_getPart(Tween *, f32);
/* matching device: the matched definition returns this address as an s32. */
Subject *rcCar_getCar();
s32 PlayerBody_drivesCar(void *);
void FollowCamera_takeCurrentView(Rig *, s128, bool);
s128 cameras_getTarget();
Matrix AngleTween_getMatrix(AngleTween *);
/* matching device: same registers as the matched definition, which names the vectors with a float or word type. */
f32 simd_getY(s128);
/* matching device: same registers as the matched definition, which names the vectors with a float or word type. */
u8 PlayerCameraBase_findWall(Camera *, s128 *, s128 *, s128, s128);
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getY(s128 v) { return getX(m2c_ee_prot3w(v)); }
static inline s128 setY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert the scalar into y while preserving x. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}
static inline s128 makeVec(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}
static inline s128 raw(Vec v) { return (s128)v; }
static inline s128 add(s128 a, s128 b) { return raw(__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a)); }
static inline s128 sub(s128 a, s128 b) { return raw(__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a)); }
static inline s128 scale(s128 a, f32 s) { return raw(__builtin_mips5900_vmulf(15, (Vec)a, s, (Vec)a)); }
static inline s128 transform(const Matrix &m, s128 p)
{
    Vec v = (Vec)p;
    Vec t;
    t = __builtin_mips5900_vmulbc(15, (Vec)m.x, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.y, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.z, v, 4, t);
    return raw(__builtin_mips5900_vmaddbc(15, t, (Vec)m.w, v, 8, t));
}

/* Stops a track at a value. */
#define HOLD(track, target) \
    do { \
        (track).value = target; \
        (track).to = target; \
        (track).from = target; \
        (track).duration = 0.0f; \
        (track).time = 0.0f; \
    } while (0)
#define HOLD_POINT(point, position) \
    do { \
        s128 ground = setY(position, 0.0f); \
        HOLD((point).ground, ground); \
        f32 height = simd_getY(position); \
        HOLD((point).height, height); \
    } while (0)
#define CURRENT(point) setY((point).ground.value, (point).height.value)

static inline bool isLocked(Camera *self) { return rcCar_getCar() && PlayerBody_drivesCar(self->owner->action); }

extern "C" void ScopeCamera_updateView(Camera *self)
{
    Rig *rig = &self->rig;
    s128 focus = self->target->table->position(self->target);
    AngleTween_update(&self->rig.yaw);
    AngleTween_update(&self->rig.pitch);
    AngleTween_update(&self->rig.roll);
    Tween_update(&self->blend);

    s128 eye;
    f32 lift;
    if (isLocked(self) && !self->released) {
        lift = 0.0f;
        eye = rcCar_getCar()->position;
        FollowCamera_takeCurrentView(rig, eye, true);
        HOLD(self->rig.swing, 0.0f);
    } else if (Tween_getPart(&self->blend, self->blend.time) < 1.0f) {
        lift = 0.0f;
        s128 view = cameras_getTarget();
        f32 blend = self->blend.value;
        eye = add(scale(self->previousEye, 1.0f - blend), scale(view, blend));
        FollowCamera_takeCurrentView(rig, eye, true);
    } else {
        eye = add(focus, transform(AngleTween_getMatrix(&self->rig.yaw), makeVec(0.0f, 0.0f, self->rig.distance.value, 0.0f)));
        lift = self->lift;
    }

    HOLD(self->rig.distance, 30.0f);
    HOLD_POINT(self->rig.eye, eye);
    HOLD(self->rig.eyeOffset.height, lift);
    self->eye = CURRENT(self->rig.eye);
    HOLD_POINT(self->rig.focus, focus);
    self->focus = CURRENT(self->rig.focus);

    s128 point, normal;
    lift = self->lift;
    /* matching device: naming both outputs first loads their addresses before the first argument. */
    s128 *pointOut = &point, *normalOut = &normal;
    if (PlayerCameraBase_findWall(self, pointOut, normalOut, add(focus, makeVec(0.0f, 15.0f, 0.0f, 0.0f)),
                      add(focus, makeVec(0.0f, lift, 0.0f, 0.0f))))
        lift = getY(sub(add(point, makeVec(0.0f, 2.0f, 0.0f, 0.0f)), focus));
    HOLD(self->rig.focusOffset.height, lift);
}
