// Finds which edge a triangle shares with its neighbour: returns the first of the triangle's corners 0 and 1 that the
// neighbour does not have, plus one; 0 when it has both and -1 when there is no neighbour.
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

struct Triangle;

extern "C" {
Triangle *func_0021B404(Triangle *, s32 index);   // neighbour
s128 func_0021B458(Triangle *, s32 index);        // corner
}

static inline s64 differs(s128 a, s128 b)
{
    s128 equal = (s128)__builtin_mips5900_pceqw((Words)a, (Words)b);
    s128 packed = (s128)__builtin_mips5900_ppach((Halves)(s128)0, (Halves)equal);
    u64 bits = packed;
    u64 inverse;
    /* matching device: invert the packed mask in one doubleword instruction. */
    asm("nor %0,$0,%1" : "=r"(inverse) : "r"(bits));
    s64 result = 0;
    if (inverse != 0) {
        result = 1;
        bits = 0; /* matching device: a dead store delays the conversion of this branch into a compare. */
    }
    return result;
}

extern "C" s32 func_0021B66C(Triangle *self, s32 index)
{
    Triangle *other = func_0021B404(self, index);
    if (!other)
        return -1;
    s128 a = func_0021B458(other, 0);
    s128 b = func_0021B458(other, 1);
    s128 c = func_0021B458(other, 2);
    s128 corner = func_0021B458(self, 0);
    if (differs(corner, a) && differs(corner, b) && differs(corner, c))
        return 1;
    corner = func_0021B458(self, 1);
    if (differs(corner, a) && differs(corner, b) && differs(corner, c))
        return 2;
    return 0;
}
