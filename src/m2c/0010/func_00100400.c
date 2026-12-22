#include "common.h"

/* One step of the blend: the lowest halfwords of both inputs side by side, masked; then both inputs move down by a byte
 * pair. */
#define STEP(d) "pinteh " d ",%1,%0\n\tqfsrv %0,$0,%0\n\tqfsrv %1,$0,%1\n\tpand " d "," d ",%5\n\t"

/* Blends two rows of packed pixels: out = a * weight.x + b * weight.y, for `bytes` bytes. Written like the packing loop
 * func_001003A8 before it: the loop is C, the packed arithmetic one block of assembly. */
void func_00100400(u128 *out, const u128 *a, const u128 *b, s32 bytes, u128 weight, u128 mask)
{
    /* matching device: fixed registers for the end of the row, the inverted mask and the packed values. */
    register u128 *end asm("v1");
    register u128 inverse asm("a3");
    __asm__ volatile("addu %0,%2,%3\n\tmtsab $0,1\n\tpnor %1,%4,$0\n\tnop"
                     : "=&r"(end), "=r"(inverse) : "r"(out), "r"(bytes), "r"(mask));
    do {
        register u128 x asm("t2") = a[0];
        register u128 y asm("t3") = b[0];
        register u128 lo asm("t4");
        register u128 hi asm("t6");
        register u128 packed asm("v0");
        /* matching device: each pointer advances after the loads. */
        __asm__("" : "+r"(x), "+r"(y));
        a++;
        __asm__("" : "+r"(b) : "r"(a));
        b++;
        /* matching device: the packed arithmetic; the last shifts of x and y have no use in retail either. */
        __asm__(STEP("%2") STEP("$13") STEP("%3") STEP("$15")
                "phmadh %2,%2,%4\n\tphmadh %3,%3,%4\n\tphmadh $13,$13,%4\n\tphmadh $15,$15,%4\n\t"
                "pand %2,%2,%6\n\tpand %3,%3,%6\n\tpand $13,$13,%6\n\tpand $15,$15,%6\n\t"
                "qfsrv %2,$0,%2\n\tqfsrv %3,$0,%3\n\tpor %2,%2,$13\n\tpor %3,%3,$15"
                : "+r"(x), "+r"(y), "=&r"(lo), "=&r"(hi)
                : "r"(weight), "r"(mask), "r"(inverse), "r"(a), "r"(b) : "$13", "$15");
        /* matching device: the store address advances before the result is packed; the store fills the delay slot. */
        __asm__("" : "+r"(out) : "r"(lo), "r"(hi));
        out++;
        __asm__("pinteh %0,%1,%2" : "=r"(packed) : "r"(hi), "r"(lo), "r"(out));
        out[-1] = packed;
    } while (end != out);
}
