/* Doubles a shape along x and z, then draws it as a coloured strip or as lines. */
/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: use the VU constant as the last matrix row. */
register Vec unit asm("vf0");

static inline u128 makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack two scalars into the even words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

struct Matrix;
extern "C" void Matrix_construct(Matrix *);

struct Matrix {
    u128 x, y, z, w;
    Matrix() { Matrix_construct(this); }
};
/* matching device: a separate type for the drawn copy, so it does not share a stack slot with the other matrices. */
struct View { u128 x, y, z, w; };

struct Shape {
    u8 pad00[0x10];
    Matrix transform;
    u128 color;
    s32 kind;
};

extern "C" {
extern const u128 D_0073BFB0[120], D_0073C7B0[108];
extern void *D_00649300;
void Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
/* matching device: both draw calls are declared with the matrix by value, which makes a new stack copy for each. */
u64 *debugDraw_drawLinePairs(u64 *, Matrix, const u128 *, s32, const u128 *);
u64 *debugDraw_drawTriangleStrip(u64 *, void *, View, s32, s32, const u128 *, const u128 *);
u128 debugDraw_passColor(u128);
void debugDraw_fillColors(u128 *, u128, s32);
}

static inline Matrix scaling(u128 v)
{
    Matrix m;
    Vec a = (Vec)v, x = a, y = a, z = a;
    x = __builtin_mips5900_vsub(14, a, a, x);
    y = __builtin_mips5900_vsub(13, a, a, y);
    z = __builtin_mips5900_vsub(11, a, a, z);
    m.x = (u128)x;
    m.y = (u128)y;
    m.z = (u128)z;
    m.w = (u128)unit;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

extern "C" u64 *DebugPrimitive_Cylinder_draw(Shape *self, u64 *packet)
{
    self->transform = self->transform * scaling(makeVec4(2.0f, 1.0f, 2.0f, 0.0f));
    switch (self->kind) {
    case 1: {
        u128 colors[108];
        debugDraw_fillColors(colors, debugDraw_passColor(self->color), 108);
        packet = debugDraw_drawTriangleStrip(packet, D_00649300, *(View *)&self->transform, 108, 0, colors, D_0073C7B0);
        break;
    }
    case 0:
        packet = debugDraw_drawLinePairs(packet, self->transform, D_0073BFB0, 120, &self->color);
        break;
    }
    return packet;
}
