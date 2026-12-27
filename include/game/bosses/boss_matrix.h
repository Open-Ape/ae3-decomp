#ifndef GAME_BOSSES_BOSS_MATRIX_H
#define GAME_BOSSES_BOSS_MATRIX_H

/* Matrices that place an object in the world: translation * rotation * scale. Needs -mvu0-use-vf1-vf31. */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "common.h"

typedef float VuFloats __attribute__((vector_size(16)));
typedef int VuWords __attribute__((vector_size(16)));
typedef long long VuDoublewords __attribute__((vector_size(16)));

/* matching device: the constant register of the vector unit, (0, 0, 0, 1) */
register VuFloats vuUnitW asm("vf0");

struct WorldMatrixRow {
    u128 q;
};

struct WorldMatrix {
    WorldMatrixRow row[4];  /* three axes and the position */
};

struct TranslationMatrix {
    VuDoublewords x, y, z;
    VuFloats w;
    TranslationMatrix() {}
    /* matching device: copy the packed axes and the VU translation row separately. */
    TranslationMatrix(const TranslationMatrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct ScaleMatrix {
    VuFloats row[4];
    ScaleMatrix() {}
    /* matching device: copy the three scale rows and supply the last row from vf0. */
    ScaleMatrix(const ScaleMatrix &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = vuUnitW;
    }
};

extern "C" {
void Matrix_construct(void *matrix);                                       /* the empty constructor */
VuFloats *Matrix_multiply(void *out, const void *left, const void *right); /* out = left * right */
WorldMatrix boss_makeLookMatrix(VuFloats direction);                          /* the rotation that looks along direction */
}

static inline TranslationMatrix translationMatrix(u128 position)
{
    TranslationMatrix m;
    Matrix_construct(&m);
    VuFloats w;
    /* matching device: reserve the destination. XYZ and W are both written before use. */
    asm("" : "=j"(w));
    w = __builtin_mips5900_vmove(7, (VuFloats)position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords one = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords y = __builtin_mips5900_pcpyud(one, zero);
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    VuWords z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (VuDoublewords)x;
    m.y = y;
    m.z = (VuDoublewords)z;
    return TranslationMatrix(m);
}

static inline ScaleMatrix scaleMatrix(u128 scale)
{
    ScaleMatrix m;
    Matrix_construct(&m);
    VuFloats v = (VuFloats)scale;
    m.row[0] = __builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = __builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = __builtin_mips5900_vsub(11, v, v, v);
    ScaleMatrix result = m;
    /* matching device: finish the temporary as well as its returned copy. */
    m.row[3] = vuUnitW;
    return result;
}

template <class Left, class Right>
static inline WorldMatrix multiplyMatrices(const Left &left, const Right &right)
{
    WorldMatrix product;
    Matrix_construct(&product);
    Matrix_multiply(&product, &left, &right);
    return product;
}

static inline WorldMatrix operator*(const TranslationMatrix &a, const WorldMatrix &b) { return multiplyMatrices(a, b); }
static inline WorldMatrix operator*(const WorldMatrix &a, const ScaleMatrix &b) { return multiplyMatrices(a, b); }

#endif
