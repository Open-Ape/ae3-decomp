/* strncat: the SDK's version of newlib's strncat. The end of the first string is found 16 bytes at a time when it is
   16-byte aligned, 8 bytes at a time when it is 8-byte aligned, then byte by byte. */
#include "common.h"

#define ONES 0x0101010101010101L
#define HIGHS 0x8080808080808080L

/* matching device: one-instruction helpers for the 128-bit operations this compiler has no C form for. */
#define PSUBB(a, b) ({ u128 r_; __asm__("psubb %0,%1,%2" : "=r"(r_) : "r"(a), "r"(b)); r_; })
#define PAND(a, b) ({ u128 r_; __asm__("pand %0,%1,%2" : "=r"(r_) : "r"(a), "r"(b)); r_; })
#define PNOT(a) ({ u128 r_; __asm__("pnor %0,$0,%1" : "=r"(r_) : "r"(a)); r_; })
#define PCPYLD(a) ({ u128 r_; __asm__("pcpyld %0,%1,%1" : "=r"(r_) : "r"(a)); r_; })
#define PCPYUD(a, b) ({ long r_; __asm__("pcpyud %0,%1,%2" : "=r"(r_) : "r"(a), "r"(b)); r_; })
#define LOW64(a) ({ long r_; __asm__("" : "=r"(r_) : "0"(a)); r_; })

char *strncat(char *s1, const char *s2, u32 n)
{
    char *s = s1;

    if (!((int)s1 & 7)) {
        /* matching device: fixed registers for the scan pointer, the alignment test and the masks. */
        register unsigned long *a asm("$7");
        register int low asm("$3") = (int)s1 & 15;

        if (!low) {
            register unsigned long highs asm("$4");
            register unsigned long ones asm("$7");
            register u128 ones128 asm("$9");
            register u128 highs128 asm("$10");
            u128 v = *(u128 *)s1;
            long found, more;

            ones = ONES;
            ones128 = PCPYLD(ones);
            highs = HIGHS;
            {
                u128 inverse = PNOT(v), t;

                v = PSUBB(v, ones128);
                /* matching device: the extra input keeps this copy after the pnor. */
                __asm__("pcpyld %0,%1,%1" : "=r"(highs128) : "r"(highs), "r"(inverse));
                t = PAND(v, inverse);
                t = PAND(t, highs128);
                found = LOW64(t);
                found |= PCPYUD(t, highs);
            }
            /* matching device: set the pointer after the test, so that it fills the branch delay slot. */
            __asm__("" : : "r"(found));
            a = (unsigned long *)s;
            if (!found) {
                a += 2;
                do {
                    u128 w = *(u128 *)a;
                    u128 t = PSUBB(w, ones128);

                    w = PNOT(w);
                    t = PAND(t, w);
                    t = PAND(t, highs128);
                    more = LOW64(t) | PCPYUD(t, highs);
                    /* matching device: advance after the test, in the branch delay slot. */
                    __asm__("" : : "r"(more));
                    a += 2;
                } while (!more);
                a -= 2;
            }
        } else {
            register unsigned long highs asm("$4");
            register unsigned long ones asm("$9");
            unsigned long v = *(unsigned long *)s1, w;

            ones = ONES;
            highs = HIGHS;
            a = (unsigned long *)s1;
            w = v - ones;
            v = ~v;
            w &= v;
            w &= highs;
            if (!w) {
                for (;;) {
                    a++;
                    /* matching device: the barrier lets the increment move into the delay slot of the loop branch. */
                    __asm__("");
                    v = *a;
                    w = ~v;
                    v -= ones;
                    v &= w;
                    v &= highs;
                    if (v)
                        break;
                }
            }
        }
        s1 = (char *)a;
    }

    {
        int c = *s1;

        n--;
        if (c) {
            do {
                s1++;
                /* matching device: as in the 8-byte loop. The four nops are the padding of a short loop; written out,
                   they are counted before the delay slot is filled. */
                __asm__("");
                c = *s1;
                __asm__("nop");
                __asm__("nop");
                __asm__("nop");
                __asm__("nop");
            } while (c);
        }
    }

    while (n != (u32)-1 && (*s1++ = *s2++)) {
        if (n == 0)
            *s1 = '\0';
        n--;
    }
    return s;
}
