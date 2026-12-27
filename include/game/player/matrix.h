#ifndef GAME_PLAYER_MATRIX_H
#define GAME_PLAYER_MATRIX_H

/* Matrices as the costumes make them: for what hangs on the player's body and for turning a direction. */

#include "game/gadgets/vector.h"

/* Four rows without the constructor of Matrix. */
struct MatrixRows {
    u128 row[4];

    MatrixRows() {}
    MatrixRows(const MatrixRows &m) { row[0] = m.row[0]; row[1] = m.row[1]; row[2] = m.row[2]; row[3] = m.row[3]; }
};

/* first a, then b: a point p goes to a * (b * p). */
template <class A, class B> static inline Matrix product(const A &a, const B &b)
{
    Matrix result;
    Matrix_multiply(&result, (const Matrix *)&a, (const Matrix *)&b);
    return result;
}

/* Moves by a way. */
static inline MatrixRows translation(u128 way)
{
    MatrixRows m;
    Matrix_construct((Matrix *)&m);
    Vector place;
    place = __builtin_mips5900_vmove(7, (Vector)way, place);
    place = __builtin_mips5900_vmove(8, vf0, place);
    VectorHalves zero = (VectorHalves)(s128)0;
    VectorHalves last = __builtin_mips5900_pcpyud(zero, (VectorHalves)__builtin_mips5900_prot3w((VectorWords)vf0));
    u128 y = (u128)__builtin_mips5900_pcpyud(last, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((VectorWords)y);
    u128 z = (u128)__builtin_mips5900_prot3w((VectorWords)x);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = (u128)place;
    return MatrixRows(m);
}

/* The four numbers as the calculations of the VU0 take them. */
static inline Vector floats(u128 v) { return (Vector)v; }

/* A direction, turned by a matrix. */
static inline u128 turned(const Matrix &m, const u128 &direction)
{
    Vector sum, result;
    sum = __builtin_mips5900_vmulbc(15, floats(m.row[0]), floats(direction), 1, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, floats(m.row[1]), floats(direction), 2, sum);
    result = __builtin_mips5900_vmaddbc(15, sum, floats(m.row[2]), floats(direction), 4, result);
    return (u128)result;
}

#endif
