#ifndef GAME_BOSSES_UNIT_MATRIX_H
#define GAME_BOSSES_UNIT_MATRIX_H

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/boss_matrix.h"

/* The four rows of a unit matrix, for objects that copy them into a matrix of their own. */
struct UnitMatrix {
    VuWords x, y, z, w;
    UnitMatrix() { Matrix_construct(this); }
    UnitMatrix(const UnitMatrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

static inline __attribute__((always_inline)) UnitMatrix unitMatrix()
{
    UnitMatrix m;
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords w = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords y = __builtin_mips5900_pcpyud(w, zero);
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    VuWords z = __builtin_mips5900_prot3w(x);
    m.w = (VuWords)w;
    m.x = x;
    m.y = (VuWords)y;
    m.z = z;
    return UnitMatrix(m);
}

#endif
