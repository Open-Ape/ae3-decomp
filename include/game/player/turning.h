#ifndef GAME_PLAYER_TURNING_H
#define GAME_PLAYER_TURNING_H

/* Rotations and matrices as the falling bodies and the Mover (mover.h) make them. */

#include "game/player/matrix.h"

extern "C" {
u128 simd_withW(u128 v, f32 w);                      /* the vector with another w */
Matrix *Matrix_fromQuaternion(Matrix *out, u128 rotation);      /* the matrix of a rotation (a quaternion) */
}

/* matching device: the last call stays a call, the compiler does not end the function with a jump to it. */
#ifndef KEEP_LAST_CALL
#define KEEP_LAST_CALL() asm("")
#endif

/* The point with another height. matching device: as withY, with another type for the lower half. */
static inline Vector onLevel(Vector point, f32 y)
{
    VectorHalves low;
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(point));
    VectorHalves high = __builtin_mips5900_pcpyud((VectorHalves)point, (VectorHalves)point);
    return (Vector)__builtin_mips5900_pcpyld(high, low);
}

/* The sum of two vectors that are kept as bits. */
static inline u128 sumOf(u128 a, u128 b)
{
    Vector sum = (Vector)a;
    return (u128)__builtin_mips5900_vadd(15, sum, (Vector)b, sum);
}

/* A matrix without the constructor of Matrix. The rows have the types that the calculations give; matching device: the order of the
 * stores depends on it. */
struct TurnRows {
    VectorHalves x, y, z;
    Vector position;

    TurnRows() { Matrix_construct(this); }
    TurnRows(const TurnRows &m) { x = m.x; y = m.y; z = m.z; position = m.position; }
};

/* A matrix whose rows have names. */
struct TurnMatrix : AxisMatrix {
    TurnMatrix() { Matrix_construct(this); }
};

/* A point is moved by b first, then by a. */
template <class A, class B> static inline TurnMatrix combined(const A &a, const B &b)
{
    TurnMatrix result;
    Matrix_multiply((Matrix *)&result, (const Matrix *)&a, (const Matrix *)&b);
    return result;
}

/* The matrix that only moves; as translation (matrix.h), with the types of TurnRows. */
static inline __attribute__((always_inline)) TurnRows movedBy(u128 way)
{
    TurnRows m;
    Vector position;
    position = __builtin_mips5900_vmove(7, (Vector)way, position);
    position = __builtin_mips5900_vmove(8, vf0, position);
    VectorHalves zero = (VectorHalves)(u128)0;
    VectorHalves last = __builtin_mips5900_pcpyud(zero, (VectorHalves)__builtin_mips5900_prot3w((VectorWords)vf0));
    VectorHalves y = __builtin_mips5900_pcpyud(last, zero);
    VectorWords x = __builtin_mips5900_prot3w((VectorWords)y);
    VectorWords z = __builtin_mips5900_prot3w(x);
    m.position = position;
    m.x = (VectorHalves)x;
    m.y = y;
    m.z = (VectorHalves)z;
    return TurnRows(m);
}

/* A rotation around an axis (length 1), as a quaternion. */
static inline u128 rotationAround(u128 axis, f32 angle)
{
    f32 half = angle * 0.5f;
    f32 sine = fastSin(half);
    Vector direction = (Vector)axis;
    u128 scaled = (u128)__builtin_mips5900_vmulf(15, direction, sine, direction);
    return simd_withW(scaled, fastCos(half));
}

#endif
