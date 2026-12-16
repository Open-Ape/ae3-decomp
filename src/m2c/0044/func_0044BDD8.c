#include "common.h"

typedef char v16qi __attribute__((mode(V16QI)));
typedef int v4si __attribute__((mode(V4SI)));
typedef long v2di __attribute__((mode(V2DI)));

s32 func_0044BDD8(s128 value, s128 key)
{
    v16qi mask;
    s128 masked, keep;
    register v4si eq asm("$5"); /* matching device: reduce into the key register */
    s64 match;

    /* matching device: pceqb against the architectural zero register */
    __asm__("pceqb %0,%1,$0\n\tpceqb %0,%0,$0" : "=r"(mask) : "r"(key));
    keep = (s128)mask;
    masked = (s128)__builtin_mips5900_pand((v2di)value, (v2di)keep);
    /* matching device: reuse the key register for the packed comparison. */
    __asm__("pceqw %0,%1,%2" : "=r"(eq) : "r"(masked), "0"(key));
    /* matching device: reduce the packed comparison to one flag */
    __asm__("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(match) : "r"(eq));
    return (s32)match;
}
