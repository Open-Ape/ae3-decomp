/* matching device: -mvu0-use-vf1-vf31 enables vector operations and the VU constant. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: take the reciprocal square root numerator from vf0.w. */
register Vec unit asm("vf0");

/* Replaces the W lane. */
static inline s128 SetW(s128 v, f32 w)
{
    m2c_ee_v4si zw;
    /* matching device: pack the float bits with the Z lane in a general register. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"((m2c_ee_v4si)v));
    zw = __builtin_mips5900_prot3w(zw);
    m2c_ee_v2di result = __builtin_mips5900_pcpyld((m2c_ee_v2di)zw, (m2c_ee_v2di)v);
    return (s128)result;
}

static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline f32 Dot(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    f32 x;
    /* matching device: extract the low word of the dot product. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* matching device: expand the packed vector in place. */
#define VEC4(x, y, z, w) m2c_ee_ppacw(m2c_ee_ppacw_bits(w, z), m2c_ee_ppacw_bits(y, x))

struct Point { Vec position, delta; };
struct Triangle {
    Point points[3];
    s128 center, previous, plane;
    f32 side1, side2, radius;
};
struct Matrix { Vec x, y, z; s128 position; };

/* Corner table of a function-local static and its guard. */
extern "C" {
extern s8 D_00732460;
extern s128 D_00732470[3];
}

/* Places the three corners with the matrix and measures the triangle. */
extern "C" void func_001847A0(Triangle *t, const Matrix *m)
{
    if (!D_00732460) {
        D_00732470[0] = VEC4(-1.0f, 0.0f, 0.0f, 1.0f);
        D_00732470[1] = VEC4(1.0f, 0.0f, 0.0f, 1.0f);
        D_00732470[2] = VEC4(0.0f, 0.0f, 1.0f, 1.0f);
        /* matching device: keep the guard store after the table. */
        *(volatile s8 *)&D_00732460 = 1;
    }
    for (s32 i = 0; i < 3; ++i) {
        Vec corner = (Vec)D_00732470[i];
        Vec v;
        v = __builtin_mips5900_vmulbc(15, m->x, corner, 1, v);
        v = __builtin_mips5900_vmaddbc(15, v, m->y, corner, 2, v);
        v = __builtin_mips5900_vmaddbc(15, v, m->z, corner, 4, v);
        t->points[i].position = (Vec)SetW((s128)v, 1.0f);
        t->points[i].delta = unit;
    }
    t->previous = t->center = SetW(m->position, 1.0f);
    t->plane = VEC4(0.0f, 0.0f, 0.0f, 0.0f);
    Vec first = t->points[0].position;
    Vec edge1 = Sub(first, t->points[1].position);
    Vec edge2 = Sub(first, t->points[2].position);
    t->side1 = __builtin_sqrtf(Dot(edge1, edge1));
    t->side2 = __builtin_sqrtf(Dot(edge2, edge2));
    t->radius = __builtin_sqrtf(Dot(first, first));
}
