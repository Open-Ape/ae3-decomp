/* newlib's strcat with the SDK's 16-byte loop. */
#include "common.h"

#define ONES 0x0101010101010101L
#define HIGHS 0x8080808080808080L

/* matching device: use the SDK build with global common subexpression elimination disabled.
   Four-byte loop alignment avoids extra padding at the loop entries. */

/* matching device: one-instruction helpers for the EE packed operations.
   LOW64 keeps the low half in place. The extra inputs in the AFTER
   helpers constrain instruction scheduling. */
#define PSUBB(d, a, b)          __asm__("psubb %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PNOT(d, a)              __asm__("pnor %0,$0,%1" : "=r"(d) : "r"(a))
#define PAND(d, a, b)           __asm__("pand %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define LOW64(d, a)             __asm__("" : "=r"(d) : "0"(a))
#define HIGH64(d, a)            __asm__("pcpyud %0,%1,%1" : "=r"(d) : "r"(a))
#define PCPYLD_AFTER(d, a, x)   __asm__("pcpyld %0,%1,%1" : "=r"(d) : "r"(a), "r"(x))
#define PSUBB_AFTER(d, a, b, x) __asm__("psubb %0,%1,%2" : "=r"(d) : "r"(a), "r"(b), "r"(x))

extern char *strcpy(char *, const char *);

/* matching device: save all 128 bits of the return address register. */
__attribute__((register_precision(ra, 128)))
char *strcat(char *dst, const char *src)
{
    /* matching device: keep the original destination in the saved register. */
    register char *result asm("$16") = dst;
    register u128 saved asm("$16");

    /* matching device: keep the first argument ready for strcpy. */
    register char *end asm("$4") = dst;

    if (!((int)result & 7)) {
        /* matching device: reuse the first argument register for the high-bit mask. */
        int low = (int)result & 15;
        unsigned long ones = ONES;
        register unsigned long highs asm("$4") = HIGHS;
        unsigned long first;

        /* matching device: expose the full width of the saved register so that
           the compiler saves and restores all 128 bits of it. */
        __asm__("" : "=r"(saved) : "0"(result));
        __asm__("" : "=r"(result) : "0"(saved));
        first = *(unsigned long *)result;

        if (!low) {
            u128 v = *(u128 *)result;
            u128 ones128, highs128;
            /* matching device: keep the first difference and the low half in the same register. */
            register u128 t asm("$3");
            register long lower asm("$3"), upper asm("$2");
            register long found asm("$3");

            PCPYLD_AFTER(ones128, ones, v);
            PCPYLD_AFTER(highs128, highs, ones128);
            PSUBB_AFTER(t, v, ones128, highs128);
            PNOT(v, v);
            PAND(t, t, v);
            PAND(t, t, highs128);
            HIGH64(upper, t);
            LOW64(lower, t);
            found = upper | lower;

            /* matching device: set the pointer in the branch delay slot. */
            __asm__("" : : "r"(found));
            end = result;
            if (!found) {
                /* matching device: start at the load. The pointer advances only
                   in the taken branch's delay slot. */
                register u128 *p asm("$6") = (u128 *)end + 1;
                long more;

                goto check16;
                do {
                    /* matching device: reuse the test registers in the opposite order. */
                    register u128 w asm("$2"), n asm("$3");
                    register long low64 asm("$2"), high64 asm("$3");

                    p++;
                check16:
                    w = *p;
                    PNOT(n, w);
                    PSUBB(w, w, ones128);
                    PAND(w, w, n);
                    PAND(w, w, highs128);
                    HIGH64(high64, w);
                    LOW64(low64, w);
                    more = low64 | high64;
                } while (!more);
                end = (char *)p;
            }
        } else {
            /* matching device: keep the loop masks separate from the first word test. */
            register unsigned long ones64 asm("$7");
            unsigned long highs64;
            unsigned long t;
            register unsigned long inverse asm("$2");

            /* matching device: copy the two masks instead of rebuilding the constants. */
            __asm__("" : "=r"(ones), "=r"(highs) : "0"(ones), "1"(highs));
            ones64 = ones;
            highs64 = highs;
            __asm__("" : "=r"(ones), "=r"(highs) : "0"(ones), "1"(highs), "r"(ones64), "r"(highs64));
            t = first - ones;
            /* matching device: subtract before inverting the first word. */
            __asm__("" : : "r"(t));
            inverse = ~first;
            t &= inverse;
            t &= highs;
            end = result;
            if (!t) {
                /* matching device: keep the scan pointer in $6 and the increment
                   in the taken branch's delay slot. */
                register unsigned long *p asm("$6") = (unsigned long *)result + 1;
                unsigned long v;

                goto check8;
                do {
                    unsigned long inverse;

                    p++;
                check8:
                    __asm__("");
                    v = *p;
                    inverse = ~v;
                    v -= ones64;
                    v &= inverse;
                    v &= highs64;
                } while (!v);
                end = (char *)p;
            }
        }
    }

    {
        int c;

        /* matching device: enter at the load and keep the pointer increment
           in the delay slot. The four nops pad the short byte loop. */
        goto test;
        do {
            end++;
        test:
            __asm__("");
            c = *end;
            __asm__("nop");
            __asm__("nop");
            __asm__("nop");
            __asm__("nop");
        } while (c);
    }

    strcpy(end, src);
    return result;
}
