/* Draws a flat 2 x 2 quad at height 0.2, white with the given alpha, with the whole texture on it. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

union FloatBits {
    f32 f;
    s32 i;
};

static inline s32 floatBits(f32 value)
{
    FloatBits u;
    u.f = value;
    return u.i;
}

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack the scalar pairs before joining them into one quadword. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
    }
    /* matching device: the last component arrives as raw float bits, already in a general register. */
    Vec4(f32 x, f32 y, f32 z, s32 w)
    {
        u128 xy, zw;
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
    }
};

struct Quad {
    Vec4 v0, v1, v2, v3;

    Quad() {}
    Quad(const Vec4 &a, const Vec4 &b, const Vec4 &c, const Vec4 &d)
    {
        v0 = a;
        v1 = b;
        v2 = c;
        v3 = d;
    }
    Vec4 *vertices() { return &v0; }
};

struct Matrix {
    u128 row[4];
};

extern "C" {
void func_00441F40(Matrix *);
extern const Matrix D_0064AEA0;
void func_00287EA8(Vec4 *, const Matrix *, const Vec4 *);
void *func_003B2448(void *, const Matrix *, s32, Vec4 *, Vec4 *, Vec4 *, s32);
}

static inline void *drawQuad(void *context, const Matrix &matrix, s32 count, Quad &uv, Vec4 &color, Quad &position)
{
    return func_003B2448(context, &matrix, count, uv.vertices(), &color, position.vertices(), 0);
}

extern "C" void *func_00287F68(void *context, f32 alpha)
{
    f32 height = 0.2f;
    Quad position;
    position = Quad(Vec4(-1.0f, height, -1.0f, 1.0f), Vec4(1.0f, height, -1.0f, 1.0f),
                    Vec4(-1.0f, height, 1.0f, 1.0f), Vec4(1.0f, height, 1.0f, 1.0f));
    Quad uv;
    uv = Quad(Vec4(0.0f, 0.0f, 1.0f, 0.0f), Vec4(1.0f, 0.0f, 1.0f, 0.0f),
              Vec4(0.0f, 1.0f, 1.0f, 0.0f), Vec4(1.0f, 1.0f, 1.0f, 0.0f));
    Quad projected;
    Matrix matrix;
    Vec4 color(1.0f, 1.0f, 1.0f, floatBits(alpha));

    func_00441F40(&matrix);
    matrix = D_0064AEA0;
    for (s32 i = 0; i < 4; i++)
        func_00287EA8(projected.vertices() + i, &matrix, position.vertices() + i);
    return drawQuad(context, matrix, 4, uv, color, position);
}
