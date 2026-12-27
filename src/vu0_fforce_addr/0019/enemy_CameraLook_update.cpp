/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations; -fforce-addr keeps the angle addresses in
   registers, which the store order needs. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix {
    s128 x, y, z, pos;
    Matrix();
};
struct Model;
struct Look;
struct Target { virtual s128 position(Look *); };

/* Layout inferred from the joint lookup, the two angle updates and the stored height. */
struct Look {
    Model *model;
    Target *target;
    f32 pitch, yaw;
    u8 pad10[0x80];
    Matrix joint;
    u8 active;
    u8 padD1[3];
    f32 pitchSpeed, yawSpeed;
    u8 padDC[4];
    s32 jointIndex;
    u8 padE4[8];
    f32 height;
};

extern "C" {
extern f32 game_pictureTime;
f32 cameraEnemy_stepAngle(bool, f32, f32, f32, f32);
void Puppet_getMarkMatrix(Model *, s32, Matrix *);
Matrix *Matrix_invert(Matrix *, const Matrix *);
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline f32 lowWord(Vec v)
{
    f32 result;
    /* matching device: extract the low word before the transfer to the FPU. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}

static inline f32 getY(Vec v) { return lowWord((Vec)__builtin_mips5900_prot3w((Words)v)); }

static inline Vec normalized(Vec v)
{
    /* The squared length and the unit vector are one variable, so the result takes the length register. */
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* Replaces the Y lane while keeping X, Z and W. */
static inline Vec withY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: insert Y in the low pair in a general register. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

static inline Vec forward()
{
    Vec v;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    v = __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
    return v;
}

static inline Vec rotate(const Matrix &m, Vec v)
{
    Vec t = v;
    t = __builtin_mips5900_vmulbc(15, (Vec)m.x, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.y, v, 2, t);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)m.z, v, 4, t);
}

static inline Vec transform(const Matrix &m, Vec p)
{
    Vec t = p;
    t = __builtin_mips5900_vmulbc(15, (Vec)m.x, p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.y, p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.z, p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)m.pos, unit, 8, t);
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Matrix inverse(const Matrix &m)
{
    Matrix result;
    return *Matrix_invert(&result, &m);
}

static inline f32 stepAway(f32 height, f32 step)
{
    if (height >= 0.0f)
        return -step;
    return step;
}

/* Turns the look angles toward the target while active, and back to rest otherwise. */
extern "C" void enemy_CameraLook_update(Look *self)
{
    if (!self->model)
        return;
    s32 active = self->active;
    if (!active && self->pitch == 0.0f && self->yaw == 0.0f)
        return;
    f32 pitchStep = self->pitchSpeed * game_pictureTime;
    f32 yawStep = self->yawSpeed * game_pictureTime;
    if (active) {
        Puppet_getMarkMatrix(self->model, self->jointIndex, &self->joint);
        Vec toTarget = normalized(withY(sub((Vec)self->target->position(self), (Vec)self->joint.pos), 0.0f));
        Vec facing = normalized(withY(rotate(self->joint, forward()), 0.0f));
        self->yaw = cameraEnemy_stepAngle(true, self->yaw, getY(cross(facing, toTarget)) * yawStep, -6.2831855f, 6.2831855f);
        Matrix inv = inverse(self->joint);
        f32 height = getY(transform(inv, (Vec)self->target->position(self)));
        if (height * self->height >= 0.0f) {
            self->pitch = cameraEnemy_stepAngle(false, self->pitch, stepAway(height, pitchStep), -0.5f, 0.5f);
        }
        self->height = height;
    } else {
        bool negative = self->pitch < 0.0f;
        self->pitch = cameraEnemy_stepAngle(false, self->pitch, negative ? pitchStep : -pitchStep,
                                    negative ? -6.2831855f : 0.0f, negative ? 0.0f : 6.2831855f);
        bool yawNegative = self->yaw < 0.0f;
        self->yaw = cameraEnemy_stepAngle(false, self->yaw, yawNegative ? yawStep : -yawStep,
                                  yawNegative ? -6.2831855f : 0.0f, yawNegative ? 0.0f : 6.2831855f);
    }
}
