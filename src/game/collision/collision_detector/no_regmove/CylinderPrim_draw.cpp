/*
 * One function of collision_detector.cpp.
 * matching device: only with -fno-regmove the matrices are multiplied in the registers of the original.
 */
#include "game/collision/collision_detector.h"

extern "C" {
f32 fastSin(f32);
f32 fastCos(f32);
}

static inline Vec fromBits(u128 bits) { return (Vec)bits; }

/* The words of two numbers side by side. matching device: see packPair; the order of the arguments differs. */
static inline u128 joinPairs(u128 xy, u128 zw) { return (u128)__builtin_mips5900_ppacw((VecWords)zw, (VecWords)xy); }

/* matching device: a separate copy of a constant, so its load stays after the call before it. */
static inline f32 keep(f32 v)
{
    f32 r;
    asm("" : "=f"(r) : "0"(v));
    return r;
}

static inline u128 addVectors(const simd::Vector &a, const simd::Vector &b)
{
    Vec t = __builtin_mips5900_vadd(15, fromBits(a.quad), fromBits(b.quad), t);
    return (u128)t;
}

static inline f32 lengthOf(const simd::Vector &v)
{
    Vec d = __builtin_mips5900_vmul(15, fromBits(v.quad), fromBits(v.quad), d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(getX((u128)d));
}

static inline Matrix translationInOrder(u128 v)
{
    Matrix m;
    VecPairs zero = (VecPairs)(s128)0;
    VecPairs w = __builtin_mips5900_pcpyud(zero, (VecPairs)__builtin_mips5900_prot3w((VecWords)vecUnit));
    VecPairs y = __builtin_mips5900_pcpyud(w, zero);
    VecWords x = __builtin_mips5900_prot3w((VecWords)y);
    VecWords z = __builtin_mips5900_prot3w(x);
    Vec position;
    position = __builtin_mips5900_vmove(7, fromBits(v), position);
    position = __builtin_mips5900_vmove(8, vecUnit, position);
    m.row[0].quad = (u128)x;
    m.row[1].quad = (u128)y;
    m.row[2].quad = (u128)z;
    m.row[3].quad = (u128)position;
    return Matrix(m);
}

static inline Matrix lookAt(u128 from, u128 target, u128 up)
{
    Matrix m;
    return Matrix(*Matrix_makeView(&m, from, target, up));
}

static inline Matrix inverse(const Matrix &a)
{
    Matrix m;
    return Matrix(*Matrix_invert(&m, &a));
}

/* A turn around the x axis. one and none are the constants 1 and (0, 0), shared with the caller. */
static inline Matrix rotationX(f32 angle, f32 one, u128 none)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = joinPairs(packPair(one, 0.0f), none), y = simd_Vector_make(0.0f, c, s, 0.0f),
         z = simd_Vector_make(0.0f, -s, c, 0.0f), w = simd_Vector_make(0.0f, 0.0f, 0.0f, one);
    m.row[0].quad = x;
    m.row[1].quad = y;
    m.row[2].quad = z;
    m.row[3].quad = w;
    return Matrix(m);
}

/* Does it stand upright? Then its place is easy to calculate. */
static inline bool isVertical(simd::Vector &v)
{
    if (lane(v, 0) == 0.0f && lane(v, 2) == 0.0f)
        return true;
    return false;
}

/* The cylinder, and its axis as a line. */
void CylinderPrim::draw(u128 color)
{
    f32 radius = Lane(&bottom, 3);
    Matrix scale, world;
    Vec mid = __builtin_mips5900_vmulf(15, fromBits(axis.quad), 0.5f, mid);
    mid = __builtin_mips5900_vadd(15, fromBits(bottom.quad), mid, mid);
    u128 center = (u128)mid;
    if (isVertical(axis)) {
        world = translationInOrder(center);
        lane(world.row[0], 0) = radius;
        lane(world.row[1], 1) = lengthOf(axis);
        lane(world.row[2], 2) = radius;
    } else {
        scale = identity();
        f32 quarterTurn = keep(1.5707964f);
        f32 one;
        /* matching device: an earlier use of the variable keeps the load of 1 after the matrix stores. */
        asm("" : "=f"(one));
        asm("" : "=m"(scale.row[2].quad) : "f"(one), "m"(scale.row[2].quad));
        one = 1.0f;
        lane(scale.row[0], 0) = radius;
        lane(scale.row[1], 1) = lengthOf(axis);
        lane(scale.row[2], 2) = radius;
        u128 eye = bottom.quad;
        u128 none;
        /* matching device: as Pair(0, 0); the memory operand keeps it after the scale is complete. */
        asm("ppacw %0,%1,%2" : "=r"(none) : "r"(0.0f), "r"(0.0f), "m"(scale.row[2].quad));
        u128 up = joinPairs(packPair(0.0f, -1.0f), none);
        world = lookAt(center, eye, up);
        world = inverse(world);
        world = world * rotationX(quarterTurn, one, none) * scale;
    }
    DbgDraw &draw = debugDraw();
    DbgDraw_addCylinder(&draw, &world, color, 0);
    DbgDraw_addLine(&draw, bottom.quad, color, addVectors(bottom, axis), color);
}
