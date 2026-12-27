#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, pos; };
struct Skeleton;
struct Model {
    u8 pad0[0x50];
    Matrix world;
    u8 pad90[0x6C];
    Skeleton *skeleton;
};
/* Inferred from the joint update and the setup code. */
struct Camera {
    u8 pad0[0x90];
    Vec direction;
    u8 padA0[0x28];
    Model *model;
};

extern "C" {
extern const Name D_006FB7D0, D_006FB7F0;
void Matrix_construct(Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void Matrix_invert(Matrix *, const Matrix *);
s32 Animator_lookUpNode(Skeleton *, const Name *, s32);
Matrix *Animator_getLocalMtxArray(Skeleton *);
Matrix *Animator_getModelMtxArray(Skeleton *);
void Animator_onLocalMtxChanged(Skeleton *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Vec cross(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return __builtin_mips5900_vmulbc(8, unit, unit, 1, v);
}

static inline Vec UnitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec negated(Vec v)
{
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, v);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

static inline s128 setW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

/* Turns the movable head of a security camera's model to where it looks; called when it is made and before it is drawn. */
extern "C" void MGSMonicaCamera_aimJoint(Camera *self)
{
    Matrix aim, root, inverse;
    Name name;
    Matrix_construct(&aim);
    Matrix_construct(&root);
    Matrix_construct(&inverse);
    s128 lo = D_006FB7D0.lo;
    Skeleton *skeleton = self->model->skeleton;
    s128 hi = D_006FB7D0.hi;
    /* matching device: load the skeleton between the two halves of the name. */
    asm("" : "+r"(lo), "+r"(hi));
    name.lo = lo;
    name.hi = hi;
    s32 rootIndex = Animator_lookUpNode(skeleton, &name, 0);
    name = D_006FB7F0;
    s32 index = Animator_lookUpNode(skeleton, &name, 0);
    Matrix *local = Animator_getLocalMtxArray(skeleton);
    Matrix *world = Animator_getModelMtxArray(skeleton);
    root = self->model->world * world[rootIndex];
    Matrix_invert(&inverse, &root);
    Vec dir = self->direction;
    Vec back = negated(dir);
    s128 z = setW((s128)back, 0.0f);
    aim.z = z;
    Vec side = normalized(cross(dir, UnitY()));
    aim.x = (s128)side;
    Vec up = cross((Vec)z, side);
    aim.y = (s128)up;
    aim.pos = (s128)unit;
    aim = inverse * aim;
    Matrix *joint = &local[index];
    aim.pos = joint->pos;
    *joint = aim;
    Animator_onLocalMtxChanged(skeleton);
}
