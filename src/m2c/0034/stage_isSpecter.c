#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

v4si *stage_getAreaName(void);
extern v4si D_007127C0;

/* matching device: pceqb against $zero (the builtin loads zero into a register first) */
static inline v4si ZeroBytes(v4si v)
{
    v4si r;
    __asm__("pceqb %0,%1,$0" : "=r"(r) : "r"(v));
    return r;
}

/* Whether the current name matches the global filter over the filter's non-zero bytes. */
s32 stage_isSpecter(void)
{
    register v4si value asm("$14") = *stage_getAreaName(); /* matching device: register pins */
    register v4si name asm("$2") = D_007127C0;
    v4si mask;
    register v4si eq asm("$2");
    register s32 r asm("$2");

    mask = ZeroBytes(ZeroBytes(name));
    value = (v4si)__builtin_mips5900_pand((v2di)value, (v2di)mask);
    __asm__("pceqw %0,%1,%2" : "=r"(eq) : "r"(value), "r"(name)); /* matching device: pceqw helper */
    __asm__("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}


