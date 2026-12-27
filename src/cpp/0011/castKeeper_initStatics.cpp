/* Static initialization of this unit's corner tables (the compiler's (initialize, priority) entry).
 * Names are inferred: four corners of one outline and six of another, all with y = 0. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Vec4 {
    v4si v;
};

static inline v4si makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v2di xy, zw;
    /* matching device: pack the two float components into the low words. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

extern "C" {
extern Vec4 D_0072DEC0[4];
extern Vec4 D_0072DF00[6];

void castKeeper_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        D_0072DEC0[0].v = makeVec4(-65.017f, 0.0f, -114.197f, 0.0f);
        D_0072DEC0[1].v = makeVec4(-86.533f, 0.0f, -20.0f, 0.0f);
        D_0072DEC0[2].v = makeVec4(86.533f, 0.0f, -20.0f, 0.0f);
        D_0072DEC0[3].v = makeVec4(65.017f, 0.0f, -114.197f, 0.0f);
    }
    /* Each global has its own test, as in the compiler's initializers. */
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        D_0072DF00[0].v = makeVec4(-65.017f, 0.0f, -114.197f, 0.0f);
        D_0072DF00[1].v = makeVec4(-94.533f, 0.0f, 6.128f, 0.0f);
        D_0072DF00[2].v = makeVec4(-94.533f, 0.0f, 51.544f, 0.0f);
        D_0072DF00[3].v = makeVec4(94.533f, 0.0f, 51.544f, 0.0f);
        D_0072DF00[4].v = makeVec4(94.533f, 0.0f, 6.128f, 0.0f);
        D_0072DF00[5].v = makeVec4(65.017f, 0.0f, -114.197f, 0.0f);
    }
}
}
