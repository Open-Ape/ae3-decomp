/*
 * Two fast loops over rows of pixels, 16 or 32 bytes at a time, with the multimedia instructions of the EE.
 * The originals were probably written in assembler: they contain steps that no compiler makes.
 */
#include "game/system/packed_pixels.h"

extern "C" {

void packedPixels_shortsToBytes(u128 *out, const u128 *in, s32 bytes, u128 limit)
{
    /* matching device: the fixed registers and the asm between the statements hold the order of the original loop. */
    register u128 *end asm("v1");
    asm volatile("addu %0,%1,%2\n\tnop" : "=r"(end) : "r"(out), "r"(bytes));
    do {
        register u128 low asm("t0") = in[0];
        register u128 high asm("t1") = in[1];
        register u128 packed asm("v0");
        asm("" : "+r"(low), "+r"(high));
        in += 2;
        asm("" : "+r"(out) : "r"(in));
        out++;
        /* Eight numbers in each register: not below 0, not above the limit; then the lower halves of all sixteen. */
        asm("pmaxh %0,%0,$0\n\tpmaxh %1,%1,$0\n\tpminh %0,%0,%3\n\tpminh %1,%1,%3\n\tppacb %2,%1,%0"
            : "+r"(low), "+r"(high), "=r"(packed) : "r"(limit), "r"(in), "r"(out));
        out[-1] = packed;
    } while (end != out);
}

/* One step of packedPixels_blend: the lowest halves of both rows side by side in `d`, every second byte masked out; then both
 * rows move down by one byte. */
#define STEP(d) "pinteh " d ",%1,%0\n\tqfsrv %0,$0,%0\n\tqfsrv %1,$0,%1\n\tpand " d "," d ",%5\n\t"

void packedPixels_blend(u128 *out, const u128 *a, const u128 *b, s32 bytes, u128 weights, u128 mask)
{
    /* matching device: fixed registers for the end of the row, the inverted mask and the packed values. */
    register u128 *end asm("v1");
    register u128 inverse asm("a3");
    asm volatile("addu %0,%2,%3\n\tmtsab $0,1\n\tpnor %1,%4,$0\n\tnop"
                 : "=&r"(end), "=r"(inverse) : "r"(out), "r"(bytes), "r"(mask));
    do {
        register u128 x asm("t2") = a[0];
        register u128 y asm("t3") = b[0];
        register u128 low asm("t4");
        register u128 high asm("t6");
        register u128 packed asm("v0");
        /* matching device: each pointer advances after the loads. */
        asm("" : "+r"(x), "+r"(y));
        a++;
        asm("" : "+r"(b) : "r"(a));
        b++;
        /* Four products of 4 pairs each (even and odd bytes, lower and upper half), of which the second byte is the result.
         * The last shifts of x and y have no use in the original either. */
        asm(STEP("%2") STEP("$13") STEP("%3") STEP("$15")
            "phmadh %2,%2,%4\n\tphmadh %3,%3,%4\n\tphmadh $13,$13,%4\n\tphmadh $15,$15,%4\n\t"
            "pand %2,%2,%6\n\tpand %3,%3,%6\n\tpand $13,$13,%6\n\tpand $15,$15,%6\n\t"
            "qfsrv %2,$0,%2\n\tqfsrv %3,$0,%3\n\tpor %2,%2,$13\n\tpor %3,%3,$15"
            : "+r"(x), "+r"(y), "=&r"(low), "=&r"(high)
            : "r"(weights), "r"(mask), "r"(inverse), "r"(a), "r"(b) : "$13", "$15");
        /* matching device: the store address advances before the result is packed; the store fills the delay slot. */
        asm("" : "+r"(out) : "r"(low), "r"(high));
        out++;
        asm("pinteh %0,%1,%2" : "=r"(packed) : "r"(high), "r"(low), "r"(out));
        out[-1] = packed;
    } while (end != out);
}

}
