#ifndef GAME_CAMERA_TURNS_H
#define GAME_CAMERA_TURNS_H

/* Matrices and quaternions that turn a direction, for the calculations of the cameras. All angles are radians. */

#include "game/collision/geometry.h"

extern "C" {
f32 fastSin(f32);
f32 fastCos(f32);
u128 simd_multiplyQuaternions(u128 a, u128 b);     /* the product of two quaternions: b turns first */
}

/* The result of a calculation as an integer: the compiler does not accept a cast there. */
static inline u128 bits(Vec v) { return (u128)v; }

/* A direction (or a point with its own w), moved by a matrix that was calculated just before: other than transform(), it
 * takes the rows out of the registers in which they still are. */
static inline Vec turn(const Matrix &m, Vec v)
{
    u128 x = m.row[0], y = m.row[1], z = m.row[2], w = m.row[3];
    Vec r;
    r = __builtin_mips5900_vmulbc(15, (Vec)x, v, 1, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)y, v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)z, v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, (Vec)w, v, 8, r);
}

/* A turn around the y axis. */
static inline Matrix rotationY(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVec(c, 0.0f, -s, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = position;
    return Matrix(m);
}

/* The quaternion that turns by twice this angle around an axis of length 1. */
static inline u128 axisTurn(Vec axis, f32 halfAngle)
{
    f32 s = fastSin(halfAngle);
    axis = scale(axis, s);
    return simd_withW((u128)axis, fastCos(halfAngle));
}

/* The turn of a quaternion as a matrix. */
static inline Matrix rotation(u128 quaternion)
{
    Matrix m;
    return Matrix(*Matrix_fromQuaternion(&m, quaternion));
}

#endif
