#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

s32 func_003C3910(void *, void *, void *, void *);

s32 func_00243260(u128 *obj, v4sf *seg)
{
    struct { u128 a, b; v2di p; v4sf d; } t;
    v4si start = (v4si)seg[0];
    /* matching device: preserve the neighboring load and store order. */
    __asm__("" : "+r"(start) : : "memory");
    v4si packed;
    /* matching device: pack the two low words. */
    __asm__("ppacw %0,%1,%2" : "=r"(packed) : "r"(*(s32 *)&seg[2]), "r"(start));
    t.a = obj[2];
    t.b = obj[3];
    t.p = __builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w(packed), (v2di)start);
    t.d = __builtin_mips5900_vsub(15, seg[1], (v4sf)start, t.d);
    return func_003C3910(&t.a, &t.b, &t.p, &t.d) != 0;
}
