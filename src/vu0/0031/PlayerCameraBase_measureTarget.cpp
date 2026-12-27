#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

static inline s128 Q(Vec v) { return (s128)v; }
static inline Vec F(s128 v) { return (Vec)v; }

static inline f32 GetX(s128 v)
{
    f32 x;
    /* matching device: extract the low vector word with EE sign extension. */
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

static inline s128 SetW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return m2c_ee_ppacw(m2c_ee_ppacw_bits(w, z), xy);
}

static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, b); }

static inline Vec Dot(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline f32 Min(f32 a, f32 b)
{
    /* matching device: issue the minimum after the bound is loaded. */
    asm("min.s %0,%1,%2" : "=f"(a) : "f"(a), "f"(b));
    return a;
}

static inline f32 Length(Vec v)
{
    return __builtin_sqrtf(GetX(Q(Dot(v, v))));
}

static inline s128 Normalize(Vec v)
{
    /* matching device: vf0 supplies the constant w component. */
    register Vec unit asm("vf0");
    f32 scale = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, Dot(v, v), 1));
    return Q(__builtin_mips5900_vmulf(15, v, scale, v));
}

struct Matrix { s128 r[4]; };

static inline s128 Transform(const Matrix &m, Vec p)
{
    Vec a = __builtin_mips5900_vmulbc(15, F(m.r[0]), p, 1, p);
    a = __builtin_mips5900_vmaddbc(15, a, F(m.r[1]), p, 2, a);
    a = __builtin_mips5900_vmaddbc(15, a, F(m.r[2]), p, 4, a);
    return Q(__builtin_mips5900_vmaddbc(15, a, F(m.r[3]), p, 8, a));
}

struct Target {
    virtual void f0();
    virtual void f1();
    virtual s128 position();
    virtual s128 facing();
};

struct Actor {
    u8 pad000[0x300];
    Vec center;
    u8 pad310[0x470];
    s128 step;
};

struct Body {
    u8 pad00[0x40];
    Actor *actor;
};

struct Camera {
    u8 pad000[0x8C];
    Target *target;
    u8 pad090[4];
    Body *body;
    u8 pad098[0x18];
    s128 origin;
    u8 pad0C0[0x2C];
    f32 originY;
    u8 pad0F0[0x2C0];
    Vec lastPosition;
    Vec lastFacing;
    Vec direction;
    s128 step;
    f32 forward, side;
    f32 screenX, screenY;
    f32 moving, resting;
    u8 pad408[8];
    s128 anchor;
    bool anchored;
};

struct View { s32 pad, id; };

extern "C" {
extern f32 game_pictureTime;
extern View *D_0064943C;
void PlayerCameraBase_setAnchored(Camera *, bool);
Target *PlayerCameraTarget_get(Actor *);
f32 fastCos(f32);
const Matrix *I3dPreparedCamera_getWorldToView(s32);
}

/* Updates how long the target has been moving or resting, and where the focus lies on screen. */
extern "C" void PlayerCameraBase_measureTarget(Camera *self)
{
    s128 focus = self->target->position();
    s128 facing = self->target->facing();
    s128 delta = SetY(Q(Sub(F(focus), self->lastPosition)), 0.0f);

    Target *target = self->target;
    if (target == PlayerCameraTarget_get(self->body->actor)) {
        f32 dt = game_pictureTime;
        self->step = self->body->actor->step;
        f32 distance = Length(F(delta));
        f32 turn = GetX(Q(Dot(F(facing), self->lastFacing)));
        if (!self->anchored && (distance >= 1.0f || turn < fastCos(0.0017453290f))) {
            self->resting = 0.0f;
            self->moving = (self->moving + dt) <? 3.0f;
        } else {
            self->moving = 0.0f;
            self->resting = Min(self->resting + dt, 3.0f);
        }
        if (self->anchored) {
            s128 anchor = self->anchor;
            s128 here = self->target->position();
            s128 away = SetY(Q(Sub(F(anchor), F(here))), 0.0f);
            if (Length(F(away)) > 15.0f)
                PlayerCameraBase_setAnchored(self, false);
        }
        s128 lift = MakeVec4(0.0f, GetY(self->step) * 100.0f, 0.0f, 0.0f);
        focus = Q(__builtin_mips5900_vadd(15, self->body->actor->center, F(lift), F(lift)));
    } else {
        self->moving = 0.0f;
        self->resting = 1000.0f;
    }

    const Matrix *camera = I3dPreparedCamera_getWorldToView(D_0064943C->id);
    Matrix view, copy;
    /* matching device: store each row twice, in this order, for the row registers. */
    s128 row0 = camera->r[0];
    copy.r[0] = row0;
    s128 row1 = camera->r[1];
    view.r[0] = row0;
    view.r[1] = row1;
    copy.r[1] = row1;
    s128 row2 = camera->r[2];
    view.r[2] = row2;
    copy.r[2] = row2;
    s128 row3 = camera->r[3];
    copy.r[3] = row3;
    view.r[3] = row3;

    /* matching device: load the receiver into a0 ahead of the virtual call, which reuses it. */
    register Target *receiver asm("a0") = self->target;
    s128 position = self->target->position();
    s128 origin = SetY(self->origin, self->originY);
    s128 offset = SetY(Q(Sub(F(position), F(origin))), 0.0f);
    s128 line = Normalize(F(offset));
    s128 screen = Transform(view, F(SetW(focus, 1.0f)));
    f32 scale = 1.0f / GetZ(screen);
    scale += scale;
    self->screenX = GetX(screen) * scale;
    self->screenY = GetY(screen) * scale;
    self->side = GetX(Q(Dot(self->direction, F(MakeVec4(-GetZ(line), 0.0f, GetX(line), 0.0f)))));
    self->forward = GetX(Q(Dot(self->direction, F(line))));
}
