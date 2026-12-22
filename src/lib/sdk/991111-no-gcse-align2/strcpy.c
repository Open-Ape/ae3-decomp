/* newlib's strcpy with the SDK's 16-byte loop. */
#include "common.h"

#define ONES 0x0101010101010101L
#define HIGHS 0x8080808080808080L

/* matching device: use the SDK build with global common subexpression elimination disabled.
   Four-byte loop alignment avoids extra padding at the loop entries. */

/* matching device: one-instruction helpers for the EE packed operations.
   LOW64 keeps the low half in place. The extra inputs in the AFTER
   helpers constrain instruction scheduling. */
#define PCPYLD(d, a)            __asm__("pcpyld %0,%1,%1" : "=r"(d) : "r"(a))
#define PAND(d, a, b)           __asm__("pand %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PCPYUD(d, a, b)         __asm__("pcpyud %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define LOW64(d, a)             __asm__("" : "=r"(d) : "0"(a))
#define PCPYLD_AFTER(d, a, x)   __asm__("pcpyld %0,%1,%1" : "=r"(d) : "r"(a), "r"(x))
#define PSUBB_AFTER(d, a, b, x) __asm__("psubb %0,%1,%2" : "=r"(d) : "r"(a), "r"(b), "r"(x))
#define PNOT_AFTER(d, a, x)     __asm__("pnor %0,$0,%1" : "=r"(d) : "r"(a), "r"(x))

/* matching device: reuse the temporary registers for the two halves of the
   null-byte test. Delay the inversion until the subtraction has issued. */
#define DETECT128(v, ones, highs) ({            \
    register u128 t asm("$2"), n asm("$3");     \
    register long upper asm("$4");              \
    register long lower asm("$2");              \
    PSUBB_AFTER(t, v, ones, highs);             \
    PNOT_AFTER(n, v, t);                        \
    PAND(t, t, n);                              \
    PAND(t, t, highs);                          \
    PCPYUD(upper, t, v);                        \
    LOW64(lower, t);                            \
    lower | upper;                              \
})

char *strcpy(char *dst, const char *src)
{
    /* matching device: keep the return value and combined address bits in separate registers. */
    register char *result asm("$7") = dst;
    char *out = result;
    register int alignment asm("$8") = (int)src | (int)result;

    if (!(alignment & 7)) {
        /* matching device: pin the 16-byte alignment test and the shared subtraction mask. */
        register int low asm("$2") = alignment & 15;
        register unsigned long ones asm("$9") = ONES;
        unsigned long highs = HIGHS;
        char *d;

        if (!low) {
            /* matching device: reuse the mask register for the loaded block and test in $3. */
            u128 ones128, highs128;
            register u128 v asm("$9");
            register long found asm("$3");

            PCPYLD(ones128, ones);
            v = *(const u128 *)src;
            PCPYLD_AFTER(highs128, highs, v);
            found = DETECT128(v, ones128, highs128);

            /* matching device: let the first test's delay slot set the destination. */
            __asm__("" : : "r"(found));
            d = result;
            if (!found) {
                do {
                    *(u128 *)d = v;
                    src += 16;
                    v = *(const u128 *)src;
                    found = DETECT128(v, ones128, highs128);
                    /* matching device: advance the destination in the delay slot. */
                    __asm__("" : : "r"(found));
                    d += 16;
                } while (!found);
            }
        } else {
            /* matching device: hold the current word across the null test. */
            register unsigned long v asm("$10") = *(const unsigned long *)src;
            unsigned long first = v - ones;

            first &= ~v;
            first &= highs;
            d = result;
            if (!first) {
                /* matching device: keep the loop result separate from the inverse. */
                register unsigned long w asm("$3");

                do {
                    unsigned long inverse;

                    *(unsigned long *)d = v;
                    src += 8;
                    v = *(const unsigned long *)src;
                    inverse = ~v;
                    w = v - ones;
                    w &= inverse;
                    w &= highs;
                    d += 8;
                } while (!w);
            }
        }
        out = d;
    }

    while ((*out++ = *src++))
        ;
    return result;
}
