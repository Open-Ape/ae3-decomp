#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

extern v4si D_00718300;
extern v4si D_00718330;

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

void *FogHandlerEntity_query(u8 *a0, v4si a1)
{
    if (Eq128(a1, D_00718300)) return a0 + 0x58;
    if (Ne128(a1, D_00718330) == 0) return a0 + 0x348;
    return 0;
}
