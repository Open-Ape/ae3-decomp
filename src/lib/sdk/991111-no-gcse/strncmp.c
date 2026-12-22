/* strncmp: newlib's strncmp with the SDK's 16-byte loop. Strings that are both 16-byte aligned are compared 16 bytes at
   a time, strings that are both 8-byte aligned 8 bytes at a time, and the rest byte by byte. */
#include "common.h"

#define ONES 0x0101010101010101L
#define HIGHS 0x8080808080808080L

/* matching device: one-instruction helpers for the 128-bit operations this compiler has no C form for. The forms that
   end in L are for results of which only the low half is looked at as a number. */
#define PSUBB(a, b) ({ u128 r_; __asm__("psubb %0,%1,%2" : "=r"(r_) : "r"(a), "r"(b)); r_; })
#define PSUBWL(a, b) ({ long r_; __asm__("psubw %0,%1,%2" : "=r"(r_) : "r"(a), "r"(b)); r_; })
#define PAND(a, b) ({ u128 r_; __asm__("pand %0,%1,%2" : "=r"(r_) : "r"(a), "r"(b)); r_; })
#define PANDL(a, b) ({ long r_; __asm__("pand %0,%1,%2" : "=r"(r_) : "r"(a), "r"(b)); r_; })
#define PNOT(a) ({ u128 r_; __asm__("pnor %0,$0,%1" : "=r"(r_) : "r"(a)); r_; })
#define PCPYLD(a) ({ u128 r_; __asm__("pcpyld %0,%1,%1" : "=r"(r_) : "r"(a)); r_; })
/* The high half of a. The other half of the result, from the last operand, is not used. */
#define HIGH64(a) ({ long r_; __asm__("pcpyud %0,%1,$4" : "=r"(r_) : "r"(a)); r_; })

int strncmp(const char *s1, const char *s2, u32 n)
{
    /* matching device: fixed registers here and below; several variables take turns in one register. */
    register unsigned long *a1 asm("$7");
    register unsigned long *a2 asm("$8");
    int align;

    if (n == 0)
        return 0;

    align = (int)s1 | (int)s2;
    if (!(align & 7)) {
        int low = align & 15;
        register int few asm("$7") = n < 16;
        register unsigned long ones asm("$9") = ONES;

        __asm__(""); /* matching device: the mask is loaded before the two conditions are joined. */
        low |= few;
        a1 = (unsigned long *)s1;
        if (!low) {
            register unsigned long highs asm("$8");
            register u128 ones128 asm("$10");
            register u128 highs128 asm("$9");
            register long part asm("$3");
            register long high asm("$2");
            register u128 v1 asm("$3");
            register u128 v2 asm("$2");

            v1 = *(u128 *)s1;
            /* matching device: the extra input and the empty asm keep this copy between the two loads. */
            __asm__("pcpyld %0,%1,%1" : "=r"(ones128) : "r"(ones), "r"(v1));
            __asm__("");
            v2 = *(u128 *)s2;
            highs = HIGHS;
            part = PSUBWL(v1, v2);
            highs128 = PCPYLD(highs);
            high = HIGH64(part);
            a2 = (unsigned long *)s2;
            __asm__(""); /* matching device: keeps the pointer copy out of the delay slot of the branch below. */
            part = high | part;
            if (part)
                goto bytes;
            /* matching device: a loop written with goto, because the compiler would align a loop statement. */
        next:
            n -= 16;
            if (n == 0)
                return 0;
            v2 = *(u128 *)a1;
            v1 = PNOT(v2);
            v2 = PSUBB(v2, ones128);
            v2 = PAND(v2, v1);
            part = PANDL(v2, highs128);
            high = HIGH64(part);
            high |= part;
            if (high)
                return 0;
            a1 += 2;
            v1 = *(u128 *)a1;
            {
                int last = n < 16;

                /* matching device: advance after the test, in the branch delay slot. */
                __asm__("" : : "r"(v1), "r"(last));
                a2 += 2;
                if (!last) {
                    /* matching device: the load below uses the pointer itself, not a copy of the sum. */
                    __asm__("" : "=r"(a2) : "0"(a2));
                    v2 = *(u128 *)a2;
                    part = PSUBWL(v1, v2);
                    high = HIGH64(part);
                    high |= part;
                    if (!high)
                        goto next;
                }
            }
        } else {
            a2 = (unsigned long *)s2;
            if (n >= 8) {
                register unsigned long highs asm("$10");

                if (*a1 != *a2)
                    goto bytes;
                n -= 8;
                __asm__(""); /* matching device: the mask is loaded after the count goes down. */
                highs = HIGHS;
                for (;;) {
                    if (n == 0 || ((*a1 - ones) & ~*a1 & highs))
                        return 0;
                    a1++;
                    a2++;
                    if (n < 8 || *a1 != *a2)
                        break;
                    n -= 8;
                }
            }
        }
        s1 = (char *)a1;
        s2 = (char *)a2;
    }
bytes:
    while (n-- > 0 && *s1 == *s2) {
        if (n == 0 || *s1 == '\0')
            return 0;
        s1++;
        s2++;
    }
    {
        /* matching device: the second byte is read first. */
        register int c2 asm("$2") = *(unsigned char *)s2;

        return *(unsigned char *)s1 - c2;
    }
}
