#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

extern v4si D_006CFAB0;
extern v4si D_006CFAC0;

static inline s64 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s64 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

s32 EnemyEntity_default_doGetMatrix(u8 *a0, v4si a1, v4si *a2)
{
    if (Eq128(a1, D_006CFAB0) || Eq128(a1, D_006CFAC0)) {
        a2[0] = *(v4si *)(a0 + 0x2D0);
        a2[1] = *(v4si *)(a0 + 0x2E0);
        a2[2] = *(v4si *)(a0 + 0x2F0);
        a2[3] = *(v4si *)(a0 + 0x300);
        return 1;
    }
    return 0;
}
