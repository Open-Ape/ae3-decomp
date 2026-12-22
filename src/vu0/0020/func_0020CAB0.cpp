#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register v4sf unit asm("vf0");

struct Matrix {
    v4sf row[4];
};

/* A translation copies its rows one by one, so its register values are stored twice. */
struct Translation {
    v2di x, y, z;
    v4sf w;
    Translation() {}
    Translation(const Translation &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* Inferred from the pivot translations and the axis-angle rotation. */
struct Pose {
    v4sf position;
    s128 unk10;
    s128 axis;
    v4sf pivot;
    f32 angle;
};

extern "C" {
void func_00441F40(void *);
void *func_00441F70(void *, const void *, const void *);
Matrix *func_00359E74(Matrix *, s128);
s128 func_0044C3C8(s128, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Matrix func_0020CAB0(const Pose &);
}

static inline Translation translation(v4sf offset)
{
    Translation m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, offset, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    v2di zero = (v2di)(s128)0;
    v2di z = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di y = __builtin_mips5900_pcpyud(z, zero);
    v4si x = __builtin_mips5900_prot3w((v4si)y);
    m.w = w;
    m.x = (v2di)x;
    m.y = y;
    m.z = (v2di)__builtin_mips5900_prot3w(x);
    return Translation(m);
}

static inline s128 axisAngle(s128 axis, f32 angle)
{
    f32 half = angle * 0.5f;
    f32 sine = func_0036DA14(half);
    v4sf xyz = (v4sf)axis;
    s128 scaled = (s128)__builtin_mips5900_vmulf(15, xyz, sine, xyz);
    return func_0044C3C8(scaled, func_0036DBF4(half));
}

static inline Matrix rotation(s128 axis, f32 angle)
{
    Matrix m, copy, temp;
    func_00441F40(&m);
    s128 q = axisAngle(axis, angle);
    func_00441F40(&temp);
    copy = *func_00359E74(&temp, q);
    m = copy;
    Matrix result = m;
    return result;
}

template <class A, class B>
static inline Matrix operator*(const A &a, const B &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

static inline v4sf negate(v4sf v)
{
    v4sf r;
    r = __builtin_mips5900_vsub(15, unit, unit, r);
    return __builtin_mips5900_vsub(15, r, v, r);
}

Matrix func_0020CAB0(const Pose &p)
{
    return translation(__builtin_mips5900_vadd(15, p.position, p.pivot, p.position))
        * rotation(p.axis, p.angle) * translation(negate(p.pivot));
}
