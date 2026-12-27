/* Draws one direction of a wire cube: the outline of the unit square repeated along the z axis. */
/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: the VU constant register has xyz zero and w one. */
register Vec unit asm("vf0");

static inline u128 makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack two scalars into the even words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};
struct Square { Vec4 a, b, c, d; };

struct Matrix;
extern "C" void Matrix_construct(Matrix *);

struct Matrix {
    u128 x, y, z, w;
    Matrix() { Matrix_construct(this); }
};

struct WireCube {
    u8 pad00[0x10];
    Matrix transform;
    s32 divisions;
    u8 pad54[0xC];
    u128 color;
};

extern "C" {
extern s64 D_0072D438;    /* guard of the static outline */
extern Square D_007725F0; /* the static outline */
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
/* matching device: the fifth argument is typed as the address of the colour; the definition takes the same register
   as a word. */
u64 *debugDraw_drawLineStrip(u64 *, const Matrix *, const Vec4 *, s32, const u128 *, bool);
}

static inline Matrix translation(u128 offset)
{
    Matrix m;
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)offset, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair zero = (Pair)(__int128_t)0;
    u128 r3 = (u128)__builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((Pair)r3, zero);
    u128 r0 = (u128)__builtin_mips5900_prot3w((Words)r1);
    u128 r2 = (u128)__builtin_mips5900_prot3w((Words)r0);
    m.w = (u128)w;
    m.x = r0;
    m.y = r1;
    m.z = r2;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

extern "C" u64 *DebugPrimitive_WireGridCube_drawSlices(WireCube *self, u64 *packet, Matrix base, f32 step)
{
    char *ready = (char *)&D_0072D438;
    if (!*ready) {
        Vec4 corner[4] = {
            makeVec4(-0.5f, -0.5f, 0.0f, 1.0f), makeVec4(-0.5f, 0.5f, 0.0f, 1.0f),
            makeVec4(0.5f, 0.5f, 0.0f, 1.0f), makeVec4(0.5f, -0.5f, 0.0f, 1.0f),
        };
        /* matching device: storing through a pointer keeps one base register for the four rows. */
        Square *square = &D_007725F0;
        square->a.q = corner[0].q;
        square->b.q = corner[1].q;
        square->c.q = corner[2].q;
        square->d.q = corner[3].q;
        *ready = 1;
    }
    Matrix m = base * translation(makeVec4(0.0f, 0.0f, -0.5f, 0.0f));
    Matrix advance = translation(makeVec4(0.0f, 0.0f, step, 0.0f));
    for (f32 z = -0.5f; z <= 0.5f; z += step) {
        packet = debugDraw_drawLineStrip(packet, &m, &D_007725F0.a, 4, &self->color, true);
        m = m * advance;
    }
    return packet;
}
