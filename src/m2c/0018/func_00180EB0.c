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

extern u8 D_006CF310[];
void *_Znwj(u32);
void EnemyEntity_default_construct(void *, s32, void *, u128, u128, v4si);

void *func_00180EB0(s32 a, u128 b, u128 c) {
    void *p = _Znwj(0xB10);
    EnemyEntity_default_construct(p, a, D_006CF310, b, c, Vec4(1.0f, 1.0f, 1.0f, 1.0f));
    return p;
}
