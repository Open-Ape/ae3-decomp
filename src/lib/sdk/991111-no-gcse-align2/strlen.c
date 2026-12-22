/* newlib's strlen with the SDK's 16-byte loop. */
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
#define PCPYUD(d, a, b)         __asm__("pcpyud %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define LOW64(d, a)             __asm__("" : "=r"(d) : "0"(a))
#define PCPYLD_AFTER(d, a, x)   __asm__("pcpyld %0,%1,%1" : "=r"(d) : "r"(a), "r"(x))
#define PSUBB_AFTER(d, a, b, x) __asm__("psubb %0,%1,%2" : "=r"(d) : "r"(a), "r"(b), "r"(x))

u32 strlen(const char *s)
{
    const char *end = s;
    const char *start = end;

    if (!((int)end & 7)) {
        /* matching device: leave the first mask in $2 by testing the alignment in $3. */
        register int low asm("$3") = (int)end & 15;
        unsigned long ones = ONES;
        const char *p = end;

        if (!low) {
            /* matching device: reuse the two test registers as the input and the packed result. */
            u128 v;
            register u128 ones128 asm("$8"), highs128 asm("$9");
            unsigned long highs;
            register u128 t asm("$2");
            register long lower asm("$2"), upper asm("$3"), found asm("$6");

            /* matching device: load through the scan pointer before building the masks. */
            __asm__("" : "=r"(p) : "0"(p));
            v = *(const u128 *)p;
            PCPYLD_AFTER(ones128, ones, v);
            /* matching device: finish the first broadcast before loading the second mask. */
            __asm__("" : : "r"(ones128));
            highs = HIGHS;
            PSUBB_AFTER(t, v, ones128, highs);
            PNOT(v, v);
            /* matching device: the additional input places the high mask after the inversion. */
            PCPYLD_AFTER(highs128, highs, v);
            PAND(t, t, v);
            PAND(t, t, highs128);
            PCPYUD(upper, t, ones128);
            LOW64(lower, t);
            found = upper | lower;

            if (!found) {
                /* matching device: enter at the load and keep the increment in the delay slot. */
                long more;

                /* matching device: keep the mask live so only a taken exit restores the pointer. */
                __asm__("" : : "r"(highs));
                p += 16;
                goto check16;
                do {
                    /* matching device: the final mask uses the old high-bit register. */
                    register u128 w asm("$2"), n asm("$3"), mask asm("$4");
                    register long low64 asm("$4"), high64 asm("$3");

                    p += 16;
                check16:
                    w = *(const u128 *)p;
                    PNOT(n, w);
                    PSUBB(w, w, ones128);
                    PAND(w, w, n);
                    PAND(mask, w, highs128);
                    PCPYUD(high64, mask, found);
                    LOW64(low64, mask);
                    more = high64 | low64;
                } while (!more);
            }
        } else {
            unsigned long v, highs, t;

            /* matching device: load through the scan pointer and keep the mask
               setup between the load and the subtraction. */
            __asm__("" : "=r"(p) : "0"(p));
            v = *(const unsigned long *)p;
            __asm__("" : : "r"(v));
            highs = HIGHS;
            __asm__("" : : "r"(highs));
            t = v - ones;
            v = ~v;
            t &= v;
            t &= highs;
            if (!t) {
                /* matching device: reload the mask and put the increment in the taken branch delay slot. */
                unsigned long ones64 = ONES;
                unsigned long w;

                p += 8;
                goto check8;
                do {
                    unsigned long inverse;

                    p += 8;
                check8:
                    __asm__("");
                    w = *(const unsigned long *)p;
                    inverse = ~w;
                    w -= ones64;
                    w &= inverse;
                    w &= highs;
                } while (!w);
            }
        }
        end = p;
    }

    {
        int c;

        /* matching device: enter at the load. The four nops pad the short byte loop. */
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
    return end - start;
}
