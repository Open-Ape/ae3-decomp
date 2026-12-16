#include "common.h"

void func_001003A8(u128 *out, const u128 *src, s32 bytes, u128 limit)
{
    /* matching device: register allocation of the aligned packing loop */
    register u128 *end asm("v1");
    __asm__ volatile("addu %0,%1,%2\n\tnop" : "=r"(end) : "r"(out), "r"(bytes));
    do {
        register u128 lo asm("t0") = src[0];
        register u128 hi asm("t1") = src[1];
        register u128 packed asm("v0");
        __asm__("" : "+r"(lo), "+r"(hi));
        src += 2;
        /* matching device: advance after reading both source vectors. */
        __asm__("" : "+r"(out) : "r"(src));
        out++;
        /* matching device: clamp eight halfwords in each input and pack to bytes */
        __asm__("pmaxh %0,%0,$0\n\tpmaxh %1,%1,$0\n\tpminh %0,%0,%3\n\tpminh %1,%1,%3\n\tppacb %2,%1,%0"
                : "+r"(lo), "+r"(hi), "=r"(packed) : "r"(limit), "r"(src), "r"(out));
        out[-1] = packed;
    } while (end != out);
}
