/* matching device: -mvu0-use-vf1-vf31 enables vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the zero delta with a unit W. */
register Vec unit asm("vf0");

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

static inline f32 Length(Vec v) { return __builtin_sqrtf(Dot(v, v)); }

/* matching device: replace the W lane with one while preserving XYZ. */
static inline s128 WithOne(s128 v)
{
    s128 high = m2c_ee_ppacw_bits(1.0f, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(high), v);
}

struct Point { Vec position, delta; };

/* The twelve corners of an icosahedron around a center, with its three edge lengths. */
struct Piece {
    Point points[12];
    s128 center, previous, plane;
    f32 radius, near, middle, far;
    Vec *corner[3];
    s16 frames, contacts;
};

struct Matrix { Vec x, y, z; s128 position; };

static inline Vec Rotate(const Matrix &m, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, m.x, v, 1, v);
    a = __builtin_mips5900_vmaddbc(15, a, m.y, v, 2, v);
    return __builtin_mips5900_vmaddbc(15, a, m.z, v, 4, v);
}

extern "C" {
/* The unit corners and the flag that marks them as filled in. */
extern s8 D_007324A0;
extern s128 D_007324B0[12];
}

static inline s128 Corner(f32 x, f32 y, f32 z) { return m2c_ee_vec4_bits(x, y, z, 1.0f); }

/* Places the corners with a matrix and measures the edges. */
extern "C" void func_0018503C(Piece *self, const Matrix *m)
{
    if (!D_007324A0) {
        s128 *corner = D_007324B0;
        corner[0] = Corner(0.0f, 1.0f, 0.0f);
        corner[1] = Corner(0.0f, 0.4472136f, 0.8944272f);
        corner[2] = Corner(0.8506508f, 0.4472136f, 0.27639320f);
        corner[3] = Corner(0.5257311f, 0.4472136f, -0.72360680f);
        corner[4] = Corner(-0.5257311f, 0.4472136f, -0.72360680f);
        corner[5] = Corner(-0.8506508f, 0.4472136f, 0.27639320f);
        corner[6] = Corner(0.5257311f, -0.4472136f, 0.72360680f);
        corner[7] = Corner(0.8506508f, -0.4472136f, -0.27639320f);
        corner[8] = Corner(0.0f, -0.4472136f, -0.8944272f);
        corner[9] = Corner(-0.8506508f, -0.4472136f, -0.27639320f);
        corner[10] = Corner(-0.5257311f, -0.4472136f, 0.72360680f);
        corner[11] = Corner(0.0f, -1.0f, 0.0f);
        /* matching device: a volatile store keeps the flag ahead of the vector stores. */
        *(volatile s8 *)&D_007324A0 = 1;
    }
    for (s32 i = 0; i < 12; ++i) {
        Vec v = Rotate(*m, (Vec)D_007324B0[i]);
        self->points[i].position = (Vec)WithOne((s128)v);
        self->points[i].delta = unit;
    }
    self->previous = self->center = WithOne(m->position);
    self->plane = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f);
    self->radius = Length(self->points[0].position);
    self->near = Length(Sub(self->points[0].position, self->points[1].position));
    self->middle = Length(Sub(self->points[0].position, self->points[6].position));
    self->far = Length(Sub(self->points[0].position, self->points[11].position));
    self->corner[0] = &self->points[0].position;
    self->corner[1] = &self->points[1].position;
    self->corner[2] = &self->points[5].position;
    self->frames = 0;
    self->contacts = 0;
}
