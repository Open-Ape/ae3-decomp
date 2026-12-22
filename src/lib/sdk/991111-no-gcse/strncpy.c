/* newlib's strncpy with the SDK's 16-byte loop. */
#include "common.h"

#define ONES 0x0101010101010101L
#define HIGHS 0x8080808080808080L

/* matching device: use -fno-gcse to keep the word reloads in the copy loop.
   Otherwise the compiler substitutes extra register copies. */

/* matching device: one-instruction helpers for the EE packed operations.
   LOW64 keeps the low half in place. The extra inputs in the AFTER
   helpers constrain instruction scheduling. */
#define PCPYLD(d, a)            __asm__("pcpyld %0,%1,%1" : "=r"(d) : "r"(a))
#define PSUBB(d, a, b)          __asm__("psubb %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PNOT(d, a)              __asm__("pnor %0,$0,%1" : "=r"(d) : "r"(a))
#define PAND(d, a, b)           __asm__("pand %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PCPYUD(d, a, b)         __asm__("pcpyud %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define LOW64(d, a)             __asm__("" : "=r"(d) : "0"(a))
#define PSUBB_AFTER(d, a, b, x) __asm__("psubb %0,%1,%2" : "=r"(d) : "r"(a), "r"(b), "r"(x))

char *strncpy(char *dst, const char *src, u32 n)
{
    /* matching device: fix the return value, address bits and both possible block sizes. */
    register char *result asm("$8") = dst;
    register int alignment asm("$7");
    register unsigned int wide asm("$10");
    register unsigned int width asm("$9");
    int unaligned;

    /* matching device: save the destination before testing either alignment. */
    __asm__("" : : "r"(result));
    alignment = (int)src | (int)dst;
    wide = 16;
    unaligned = alignment & 7;
    width = 8;
    /* matching device: prepare both widths before the first branch. */
    __asm__("" : : "r"(width), "r"(wide), "r"(unaligned));

    if (!unaligned) {
        /* matching device: put the second alignment check in the first delay slot. */
        register int low asm("$2") = alignment & 15;
        int small;

        /* matching device: share the destination and the low halves of the masks on both paths. */
        register char *d asm("$7");
        register unsigned long ones64 asm("$9"), highs64 asm("$10");
        unsigned long word;

        if (!low)
            width = wide;
        /* matching device: finish selecting the width before branching on alignment. */
        __asm__("" : : "r"(width));
        if (!low) {
            /* matching device: pin the masks and the two halves of the packed test. */
            unsigned long mask;
            register u128 v asm("$3"), t asm("$2");
            register u128 ones128 asm("$9"), highs128 asm("$10");
            register long upper asm("$3"), lower asm("$2"), found asm("$3");
            long more;

            small = n < width;
            if (small)
                goto bytes;

            mask = ONES;
            v = *(const u128 *)src;
            PCPYLD(ones128, mask);
            /* The SDK performs the first subtraction on the inverted bytes. */
            PNOT(v, v);
            mask = HIGHS;
            PSUBB_AFTER(t, v, ones128, mask);
            PCPYLD(highs128, mask);
            PAND(t, t, v);
            PAND(t, t, highs128);
            PCPYUD(upper, t, dst);
            LOW64(lower, t);
            found = lower | upper;

            /* matching device: initialize the destination in the branch delay slot. */
            __asm__("" : : "r"(found));
            d = result;
            if (found)
                goto finish;

            /* matching device: store through the block pointer, even on the first iteration. */
            __asm__("" : "=r"(d) : "0"(d));
            v = *(const u128 *)src;
            n -= 16;
            src += 16;
            small = n < 16;
            /* matching device: advance the source and test the count before the store. */
            __asm__("" : : "r"(small), "r"(src));
            *(u128 *)d = v;
            d += 16;
            if (small)
                goto finish;

            t = *(const u128 *)src;
            PNOT(v, t);
            PSUBB(t, t, ones128);
            PAND(t, t, v);
            PAND(t, t, highs128);
            PCPYUD(upper, t, dst);
            LOW64(lower, t);
            more = lower | upper;

            /* The SDK uses the next packed load to enter the 8-byte copy loop.
               The scalar test uses the low halves of the two masks. */
            LOW64(ones64, ones128);
            LOW64(highs64, highs128);
            if (!more)
                goto load16;
        } else {
            /* matching device: keep the two possible loads in the same register. */
            unsigned long t;
            register u128 block asm("$3");

            small = n < width;
            if (small)
                goto bytes;
            word = *(const unsigned long *)src;
            ones64 = ONES;
            highs64 = HIGHS;
            t = word - ones64;
            word = ~word;
            t &= word;
            t &= highs64;

            /* matching device: initialize the destination in the branch delay slot. */
            __asm__("" : : "r"(t));
            d = result;
            if (t)
                goto finish;

            do {
                word = *(const unsigned long *)src;
                /* matching device: give both loads a common register view.
                   Only the low 64 bits are stored. */
                __asm__("" : "=r"(block) : "0"(word));
                goto copy8;
            load16:
                block = *(const u128 *)src;
            copy8:
                LOW64(word, block);
                /* matching device: keep the original pointer live so the packed
                   load can fill the taken branch's delay slot. */
                __asm__("" : : "r"(dst));

                n -= 8;
                src += 8;
                small = n < 8;
                /* matching device: as in the 16-byte store, test the count first. */
                __asm__("" : : "r"(small), "r"(src));
                *(unsigned long *)d = word;
                d += 8;
                if (small)
                    break;

                t = *(const unsigned long *)src;
                word = ~t;
                t -= ones64;
                t &= word;
                t &= highs64;
            } while (!t);
        }

    finish:
        dst = d;
    }

bytes:
    for (;;) {
        u32 remaining = n;

        if (!n)
            break;
        /* matching device: copy the count in the delay slot, then decrement it. */
        __asm__("" : : "r"(remaining));
        n--;
        if (!(*dst++ = *src++)) {
            while (n-- > 0)
                *dst++ = 0;
            break;
        }
    }
    return result;
}
