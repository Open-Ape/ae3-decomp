/* Static construction of eight 4x4 curve matrices, the (initialize, priority) entry of this unit. The rows are the
   powers t^3 to t^0. Entries 0 and 2 are the quadratic and cubic Bezier bases, and entries 1 and 3 give the derivatives
   from the control-point differences. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack two scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: the same for the upper pair. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Matrix { u128 row[4]; };

extern "C" {
extern Matrix D_00744DD0[8];
void func_004526F8(Matrix *, u128, u128, u128, u128);
void func_003700FC(s32 init, s32 priority);
}

void func_003700FC(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        func_004526F8(&D_00744DD0[0], MakeVec4(0.0f, 0.0f, 0.0f, 0.0f), MakeVec4(1.0f, -2.0f, 1.0f, 0.0f),
                      MakeVec4(-2.0f, 2.0f, 0.0f, 0.0f), MakeVec4(1.0f, 0.0f, 0.0f, 0.0f));
        func_004526F8(&D_00744DD0[1], MakeVec4(0.0f, 0.0f, 0.0f, 0.0f), MakeVec4(0.0f, 0.0f, 0.0f, 0.0f),
                      MakeVec4(-2.0f, 2.0f, 0.0f, 0.0f), MakeVec4(2.0f, 0.0f, 0.0f, 0.0f));
        func_004526F8(&D_00744DD0[2], MakeVec4(-1.0f, 3.0f, -3.0f, 1.0f), MakeVec4(3.0f, -6.0f, 3.0f, 0.0f),
                      MakeVec4(-3.0f, 3.0f, 0.0f, 0.0f), MakeVec4(1.0f, 0.0f, 0.0f, 0.0f));
        func_004526F8(&D_00744DD0[3], MakeVec4(0.0f, 0.0f, 0.0f, 0.0f), MakeVec4(3.0f, -6.0f, 3.0f, 0.0f),
                      MakeVec4(-6.0f, 6.0f, 0.0f, 0.0f), MakeVec4(3.0f, 0.0f, 0.0f, 0.0f));
        func_004526F8(&D_00744DD0[4], MakeVec4(1.0f, 0.0f, -1.0f, 0.0f), MakeVec4(-1.0f, -1.0f, 2.0f, 0.0f),
                      MakeVec4(-1.0f, 1.0f, 0.0f, 0.0f), MakeVec4(1.0f, 0.0f, 0.0f, 0.0f));
        func_004526F8(&D_00744DD0[5], MakeVec4(0.0f, 0.0f, 0.0f, 0.0f), MakeVec4(-3.0f, -3.0f, 0.0f, 0.0f),
                      MakeVec4(2.0f, 4.0f, 0.0f, 0.0f), MakeVec4(1.0f, 0.0f, 0.0f, 0.0f));
        func_004526F8(&D_00744DD0[6], MakeVec4(1.0f, 1.0f, -1.0f, -1.0f), MakeVec4(-1.0f, -2.0f, 1.0f, 2.0f),
                      MakeVec4(-1.0f, 1.0f, 0.0f, 0.0f), MakeVec4(1.0f, 0.0f, 0.0f, 0.0f));
        func_004526F8(&D_00744DD0[7], MakeVec4(0.0f, 0.0f, 0.0f, 0.0f), MakeVec4(-3.0f, -6.0f, -3.0f, 0.0f),
                      MakeVec4(2.0f, 6.0f, 4.0f, 0.0f), MakeVec4(1.0f, 0.0f, 0.0f, 0.0f));
        /* matching device: a dead store after the last call keeps it from becoming a jump. */
        init = 0;
    }
}
