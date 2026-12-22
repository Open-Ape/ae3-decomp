/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector arithmetic. */
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register v4sf unit asm("vf0");

struct Matrix;

extern "C" {
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, s128);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_0044C3C8(s128, f32);
}

/* Four rows; the last one is the translation. */
struct Vec4 {
    s128 q;
};

struct Matrix {
    Vec4 r[4];
};

/* The same matrix with the translation row as a VU0 vector. */
struct Rows {
    s128 x, y, z;
    v4sf w;
    Rows() { func_00441F40((Matrix *)this); }
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

static inline Rows Translate(s128 t)
{
    Rows m;
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    v2di zero = (v2di)(__int128_t)0;
    v2di last = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di y = __builtin_mips5900_pcpyud(last, zero);
    v4si x = __builtin_mips5900_prot3w((v4si)y);
    v4si z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (s128)x;
    m.y = (s128)y;
    m.z = (s128)z;
    return Rows(m);
}

static inline Matrix RotateY(f32 angle)
{
    Matrix m;
    func_00441F40(&m);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 x = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = x;
    m.r[1].q = y;
    m.r[2].q = z;
    m.r[3].q = w;
    return Matrix(m);
}

static inline Matrix Rotate(s128 q)
{
    Rows m;
    return Matrix(*func_00359E74((Matrix *)&m, q));
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, (const Matrix *)&a, &b);
    return r;
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

static inline v4sf Cross(v4sf a, v4sf b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline f32 Dot(v4sf a, v4sf b)
{
    v4sf v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    f32 x;
    /* matching device: extract the low word of the dot product. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* Join an axis and a scalar without a call. */
static inline s128 PackQuat(s128 axis, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, axis);
    return m2c_ee_pcpyld(m2c_ee_prot3w(zw), axis);
}

/* Half-angle parts of the shortest rotation from unit vector a to b. */
static inline f32 HalfArc(v4sf a, v4sf b, v4sf &axis)
{
    axis = Cross(a, b);
    f32 root = __builtin_sqrtf((Dot(a, b) + 1.0f) * 2.0f);
    axis = __builtin_mips5900_vmulf(15, axis, 1.0f / root, axis);
    return root * 0.5f;
}

static inline s128 ArcInline(v4sf a, v4sf b)
{
    v4sf axis;
    f32 w = HalfArc(a, b, axis);
    return PackQuat((s128)axis, w);
}

static inline s128 Arc(v4sf a, v4sf b)
{
    v4sf axis;
    f32 w = HalfArc(a, b, axis);
    return func_0044C3C8((s128)axis, w);
}

/* Place an object at position and turn its forward axis (-Z) to direction.
   When direction is almost +Z, start from +Z and add a half turn about Y. */
extern "C" Matrix func_0023E46C(s128 position, s128 direction)
{
#ifdef VERSION_SCPS_15096
    return Translate(position) * Rotate(ArcInline((v4sf)m2c_ee_vec4_bits(0.0f, 0.0f, -1.0f, 0.0f), (v4sf)direction));
#else
    v4sf forward = (v4sf)m2c_ee_vec4_bits(0.0f, 0.0f, -1.0f, 0.0f);
    if (Dot((v4sf)direction, forward) <= -0.995f) {
        return Translate(position)
            * Rotate(ArcInline((v4sf)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f), (v4sf)direction))
            * RotateY(3.1415927f);
    } else {
        return Translate(position) * Rotate(Arc(forward, (v4sf)direction));
    }
#endif
}
