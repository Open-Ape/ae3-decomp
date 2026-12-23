#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

extern v4si D_006CFA50;
extern v4si D_006CFB50;

static inline s64 Ne128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s64 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0" : "=r"(r) : "r"(t));
    return r;
}

static inline s64 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s64 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

void *EnemyEntity_zak_gen_sky_query(u8 *a0, v4si a1)
{
    if (Eq128(a1, D_006CFA50)) return a0 + 0x58;
    if (Ne128(a1, D_006CFB50) == 0) return a0 + 0x60;
    return 0;
}
