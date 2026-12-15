#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern v4si D_0073A0D0;
extern u8 D_0073A0E0[];
extern s32 D_0073A1A8;
void func_004CC8D4(void *);

void func_001EA694(s32 a, s32 b) {
    if (((b ^ 0xFFFF) | (a ^ 1)) == 0) {
        D_0073A0D0 = Vec4(80.0f, 120.0f, 0.0f, 0.0f);
        func_004CC8D4(D_0073A0E0);
        D_0073A1A8 = 0;
    }
}
