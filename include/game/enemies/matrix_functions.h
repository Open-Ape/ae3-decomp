#ifndef GAME_ENEMIES_MATRIX_FUNCTIONS_H
#define GAME_ENEMIES_MATRIX_FUNCTIONS_H

/* Calculations with EnemyMatrix. Needs -mvu0-use-vf1-vf31. */

#include "game/enemies/action_vector.h"
#include "game/enemies/enemy_matrix.h"

extern "C" {
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);                         /* a vector */
EnemyMatrix *Matrix_multiply(EnemyMatrix *out, const EnemyMatrix *left, const EnemyMatrix *right); /* out = left * right */
EnemyMatrix *Matrix_invert(EnemyMatrix *out, const EnemyMatrix *matrix);                         /* the inverse */
f32 fastSin(f32 angle);
f32 fastCos(f32 angle);
}

static inline EnemyMatrix operator*(const EnemyMatrix &left, const EnemyMatrix &right)
{
    EnemyMatrix product;
    Matrix_multiply(&product, &left, &right);
    return product;
}

static inline EnemyMatrix invert(const EnemyMatrix &matrix)
{
    EnemyMatrix space;
    return *Matrix_invert(&space, &matrix);
}

/* Spreads x, y and z of a vector over the diagonal. */
static inline void setDiagonal(EnemyMatrix &m, Floats v)
{
    m.row[0] = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.row[3].quad = (u128)unitW;
}

/* The matrix that makes everything larger or smaller. */
static inline EnemyMatrix scaleMatrix(Floats factors)
{
    EnemyMatrix m;
    setDiagonal(m, factors);
    return EnemyMatrix(m);
}

static inline EnemyMatrix scaleMatrix(f32 factor)
{
    EnemyMatrix m;
    Floats v = (Floats)simd_Vector_make(factor, factor, factor, 0.0f);
    setDiagonal(m, v);
    return EnemyMatrix(m);
}

/* A place in space: the vector with 1 as w. */
static inline u128 asPoint(u128 v)
{
    s128 high = m2c_ee_ppacw_bits(1.0f, v);
    return (u128)m2c_ee_pcpyld(m2c_ee_prot3w(high), (s128)v);
}

#endif
