#include "common.h"

/* Returns v with lane y replaced: the game's lane-insert helper shape (see func_00359CE4), the scalar going
 * straight from its GPR into pextlw. */
typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

u128 func_0047DACC(u128 v, f32 y)
{
    register f32 lane asm("$15") = y; /* matching device: register pins */
    register v4si t asm("$15");
    register v2di r asm("$4") = (v2di)v;

    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(lane), "r"(r));
    r = __builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud(r, r), (v2di)t);
    return (u128)r;
}
