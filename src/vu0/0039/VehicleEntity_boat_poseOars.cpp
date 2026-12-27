#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the reciprocal square roots. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Layout inferred from the joint arrays, matrix calls and field accesses. */
struct Matrix;
extern "C" {
void Matrix_construct(Matrix *);
void boss_Matrix_construct(Matrix *, s128, s128, s128, s128);
}
struct Matrix {
    s128 x, y, z, w;
    Matrix() { Matrix_construct(this); }
    Matrix(s128 a, s128 b, s128 c, s128 d) { boss_Matrix_construct(this, a, b, c, d); }
    void setBasis(const s128 &a, const s128 &b, const s128 &c) { x = a; y = b; z = c; }
};
struct Skeleton {
    u8 pad[0x80];
    Matrix world;
};
struct Model {
    u8 pad[0xFC];
    Skeleton *skeleton;
};
struct Owner {
    u8 pad0[0x8D0];
    Model *model;
    u8 pad8D4[0x16C];
    Vec leftTarget;
    u8 padA50[0x30];
    Vec rightTarget;
    bool leftAim, rightAim;
    s32 leftJoint, rightJoint;
};

extern "C" {
Matrix *Animator_getModelMtxArray(Skeleton *);
void Animator_onModelMtxChanged(Skeleton *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
Matrix *Matrix_invert(Matrix *, const Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, Vec);
Vec simd_withW(Vec, f32);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    Matrix_multiply(&m, &a, &b);
    return m;
}

static inline s128 bits(Vec v) { return (s128)v; }

/* matching device: always_inline keeps all six constant packs in the caller. */
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w) __attribute__((always_inline));
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Vec products(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return d;
}

/* As above, but the scaled row replaces the input instead of the sum. */
static inline void normalizeRow(s128 &row)
{
    Vec v = *(Vec *)&row;
    Vec d = products(v, v);
    *(Vec *)&row = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), v);
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline f32 low(Vec v)
{
    f32 f;
    /* matching device: read the packed low lane as a float. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* Rotation taking the unit vector a to the unit vector b. */
static inline Vec between(s128 a, Vec b)
{
    f32 d = low(products((Vec)a, b)) + 1.0f;
    f32 len = __builtin_sqrtf(d + d);
    Vec axis = cross((Vec)a, b);
    return simd_withW(__builtin_mips5900_vmulf(15, axis, 1.0f / len, axis), len * 0.5f);
}

static inline Vec normalizedQuat(Vec q)
{
    Vec s = __builtin_mips5900_vmul(15, q, q, q);
    Vec t = __builtin_mips5900_vmulbc(15, unit, s, 1, unit);
    t = __builtin_mips5900_vmaddbc(15, t, unit, s, 2, unit);
    t = __builtin_mips5900_vmaddbc(15, t, unit, s, 4, unit);
    s = __builtin_mips5900_vmaddbc(15, t, unit, s, 8, s);
    return __builtin_mips5900_vmulf(15, q, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, s, 8)), q);
}

static inline s128 withW(s128 v, f32 w)
{
    /* matching device: interleave the new W with the original Z. */
    s128 t = m2c_ee_ppacw_bits(w, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(t), v);
}

/* The left joint points away from its target, the right joint towards it. */
struct Left {
    static inline Vec facing(Vec v) { return sub(sub(unit, unit), v); }
    static inline f32 restY() { return -1.0f; }
};
struct Right {
    static inline Vec facing(Vec v) { return v; }
    static inline f32 restY() { return 1.0f; }
};

template <class Side>
static inline void aim(Owner *self, s32 &joint, const Vec &target)
{
    Skeleton *skeleton = self->model->skeleton;
    Matrix *joints = Animator_getModelMtxArray(skeleton);
    Matrix base = skeleton->world;
    Matrix world = base * joints[joint];
    Vec pos = *(Vec *)&world.w;
    Vec delta = sub(target, pos);
    s128 forward = bits(normalized(Side::facing(delta)));
    s128 side = bits(normalized(cross(delta, (Vec)vec4(0.0f, 1.0f, 0.0f, 0.0f))));
    Vec up = normalized(cross((Vec)side, (Vec)forward));
    Matrix look(forward, bits(up), side, bits(pos));
    normalizeRow(base.x);
    normalizeRow(base.y);
    normalizeRow(base.z);
    Matrix inverse;
    Matrix_invert(&inverse, &base);
    Matrix local;
    local = inverse * look;
    joints[joint].setBasis(local.x, local.y, local.z);
    Animator_onModelMtxChanged(skeleton);
}

template <class Side>
static inline void relax(Owner *self, s32 &joint)
{
    Matrix *joints = Animator_getModelMtxArray(self->model->skeleton);
    const Matrix &rest = joints[joint];
    Vec q = between(rest.x, normalized((Vec)vec4(2.0f, Side::restY(), 0.0f, 0.0f)));
    q = __builtin_mips5900_vmul(15, q, (Vec)vec4(0.5f, 0.5f, 0.5f, 1.0f), q);
    q = normalizedQuat(q);
    Matrix turn;
    Matrix_fromQuaternion(&turn, q);
    Matrix &current = joints[joint];
    s128 origin = current.w;
    current = turn * current;
    Matrix &out = joints[joint];
    out.w = withW(origin, 1.0f);
}

/* Points both oars at the hands of the rowing player; an oar without a new target this frame turns back towards its
 * rest position. */
extern "C" void VehicleEntity_boat_poseOars(Owner *self)
{
    if (self->leftAim) {
        aim<Left>(self, self->leftJoint, self->leftTarget);
        self->leftAim = false;
    } else {
        relax<Left>(self, self->leftJoint);
    }
    if (self->rightAim) {
        aim<Right>(self, self->rightJoint, self->rightTarget);
        self->rightAim = false;
    } else {
        relax<Right>(self, self->rightJoint);
    }
}
