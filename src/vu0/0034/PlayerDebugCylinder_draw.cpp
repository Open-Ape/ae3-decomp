/* Draws a debug shape: builds its matrix from the forward axis, radius and height and takes the colour by index. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

static inline Vec scale(s128 bits, f32 f)
{
    Vec v = (Vec)bits;
    Vec r = __builtin_mips5900_vmulf(15, v, f, v);
    return r;
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getZ(s128 v)
{
    return getX((s128)__builtin_mips5900_pcpyud((Pair)v, (Pair)(s128)0));
}

static inline s128 pack(f32 x, f32 y)
{
    s128 r;
    /* matching device: pack the two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline s128 makeVec(f32 x, f32 y, f32 z, f32 w)
{
    s128 hi = pack(z, w);
    s128 lo = pack(x, y);
    return (s128)__builtin_mips5900_ppacw((Words)hi, (Words)lo);
}

static inline s128 setY(s128 v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (s128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

/* Layouts and names inferred from the accesses below. */
struct Matrix {
    Vec x, y, z, pos;
};

struct Shape {
    u32 kind;
    s32 color;
    u8 pad[8];
    s128 pos, axis;
    f32 radius, height, scale;
};

extern "C" {
extern s8 D_0072C6C8;
extern u8 D_0072C6E0[];
s128 playerDebug_getColor(s32);
void Matrix_construct(Matrix *);
void DbgDraw_construct(void *);
void DbgDraw_addWireSector(void *, Matrix *, s128, f32);

void PlayerDebugCylinder_draw(Shape *shape)
{
    Matrix m;
    s128 color = playerDebug_getColor(shape->color);
    Matrix_construct(&m);
    f32 radius = shape->radius;
    /* matching device: keep the axis in t3 while the side vector is packed. */
    register s128 axis asm("t3") = shape->axis;
    m.z = scale(axis, radius);
    m.x = scale(makeVec(-getZ(axis), 0.0f, getX(axis), 0.0f), radius);
    f32 height = shape->height + shape->height;
    *(s128 *)&m.pos = shape->pos;
    m.y = (Vec)setY(0, shape->scale);
    if (!D_0072C6C8) {
        DbgDraw_construct(D_0072C6E0);
        D_0072C6C8 = 1;
    }
    DbgDraw_addWireSector(D_0072C6E0, &m, color, height);
}
}
