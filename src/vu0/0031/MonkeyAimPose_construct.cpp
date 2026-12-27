/* The second copy of MonkeyAimPose_construct_base: aims a model's upper body at a point with two joint rotations, and tilts the facing
   direction by the same amount. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

extern "C" void Matrix_construct(void *);

/* Layouts and names are inferred from this function, its callees and its callers. */
struct Name { s128 lo, hi; };
struct Matrix {
    s128 x, y, z, w;
    Matrix() { Matrix_construct(this); }
};
struct Model;
struct Pose {
    Matrix arm, neck;
    s128 direction;
};

extern "C" {
extern const Name D_00707880;
s32 Puppet_findNode(Model *, const Name *, s32);
/* matching device: the matched definition returns this address as an s32. */
Matrix *Puppet_getNodeMatrices(Model *);
Matrix *Puppet_getMatrix(Model *);
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getY(s128 v) { return getX(m2c_ee_prot3w(v)); }
static inline s128 raw(Vec v) { return (s128)v; }

static inline s128 setY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert the scalar into y while preserving x. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }
static inline f32 length(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(getX(raw(d)));
}
static inline Vec transform(const Matrix &m, Vec p)
{
    Vec t;
    t = __builtin_mips5900_vmulbc(15, (Vec)m.x, p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.y, p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.z, p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)m.w, p, 8, t);
}
/* The point the matrix moves the origin to. The first row is read before the constant, which lets the compiler load
   all rows ahead of the products. */
static inline Vec origin(const Matrix &m)
{
    Vec x = (Vec)m.x;
    Vec p = unit;
    Vec t;
    t = __builtin_mips5900_vmulbc(15, x, p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.y, p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.z, p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)m.w, p, 8, t);
}
static inline Vec UnitX()
{
    Vec v;
    v = __builtin_mips5900_vsub(14, unit, unit, v);
    v = __builtin_mips5900_vaddbc(1, unit, unit, 8, v);
    return v;
}
static inline Vec UnitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}
static inline Matrix Identity()
{
    Matrix m;
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Matrix(m);
}

/* A placement form without throw(), so the result is not tested for null. */
inline void *operator new(unsigned int, void *p) { return p; }

/* The storage holds the result. Callers declare this function as returning a Pose by value, which passes the same
   hidden address. */
extern "C" void MonkeyAimPose_construct(void *storage, Model *model, s128 target, s128 facing, f32 weight)
{
    Pose *pose = new (storage) Pose;
    Name bone = D_00707880;
    s32 index = Puppet_findNode(model, &bone, 0);
    Matrix *joint = Puppet_getNodeMatrices(model) + index;
    Matrix *world = Puppet_getMatrix(model);
    Vec head = transform(*world, origin(*joint));
    Vec offset = sub((Vec)target, head);
    f32 distance = length(offset);
    if (distance < 1.0f) {
        pose->arm = Identity();
        pose->neck = Identity();
        pose->direction = facing;
        return;
    }
    Vec lean = scale(offset, 1.0f / distance);
    f32 s = ((getY(raw(lean)) >? -0.4f) <? 0.4f) * weight;
    f32 c = __builtin_sqrtf(1.0f - s * s);
    pose->arm.x = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f);
    pose->arm.y = raw(UnitY());
    pose->arm.z = m2c_ee_vec4_bits(s, 0.0f, c, 0.0f);
    pose->arm.w = raw(unit);
    pose->neck.x = raw(UnitX());
    pose->neck.y = m2c_ee_vec4_bits(0.0f, c, -s, 0.0f);
    pose->neck.z = m2c_ee_vec4_bits(0.0f, s, c, 0.0f);
    pose->neck.w = raw(unit);
    pose->direction = setY(raw(scale((Vec)facing, c)), s);
}
