/* strcmp: newlib's strcmp with the SDK's 16-byte loop. Strings that are both 16-byte aligned are compared 16 bytes at a
   time, strings that are both 8-byte aligned 8 bytes at a time, and the rest byte by byte. */
#include "common.h"

/* matching device: the empty asm keeps a result in the register named for its variable. */
#define SET(d, value) __asm__("" : "=r"(d) : "0"(value))
/* matching device: an empty asm that only uses a value, so that it stays in its register up to this point. */
#define USE(value) __asm__("" : : "r"(value))
/* matching device: the 64-bit masks are built with shifts; as plain constants this compiler loads them from memory. */
#define MASK(d, word, half) \
    (__extension__({ SET(d, word); SET(d, (d) << 16); SET(d, (d) | (half)); SET(d, (d) << 16); SET(d, (d) | (half)); }))

/* matching device: one-instruction helpers for the 128-bit operations. HIGH64 takes the high half of a register; the
   other half of its result, from the last operand, is not used. The pnor has to be the compiler's own instruction,
   because it fills the delay slot of the 16-byte loop's branch, where the compiler never puts an asm. */
typedef int v2di __attribute__((mode(V2DI)));
#define PNOT(a) ((u128)__builtin_mips5900_pnor((v2di)(u128)0, (v2di)(a)))
#define PSUBB(d, a, b) __asm__("psubb %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PSUBW(d, a, b) __asm__("psubw %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PAND(d, a, b) __asm__("pand %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PCPYLD(d, a) __asm__("pcpyld %0,%1,%1" : "=r"(d) : "r"(a))
#define HIGH64(d, a) __asm__("pcpyud %0,%1,$4" : "=r"(d) : "r"(a))
/* LOW64 keeps the low half of a 128-bit value in place. */
#define LOW64(d, a) __asm__("" : "=r"(d) : "0"(a))

int strcmp(const char *s1, const char *s2)
{
    /* matching device: fixed registers here and below; several variables take turns in one register. */
    register int c1 asm("$2");
    register int byte asm("$3");
    register int align asm("$8") = (int)s1 | (int)s2;
    register int unaligned asm("$2") = align & 7;

    if (!unaligned) {
        register int low asm("$9") = align & 15;
        register unsigned long ones asm("$7");
        register unsigned long highs asm("$6");
        register unsigned long word1 asm("$2");
        register unsigned long word2 asm("$3");

        MASK(ones, 0x01010101, 0x0101);
        MASK(highs, (int)0x80808080, 0x8080);
        word1 = *(unsigned long *)s2;
        if (!low) {
            register u128 ones128 asm("$8");
            register u128 highs128 asm("$10");
            register u128 a asm("$2");
            register u128 b asm("$3");
            register u128 difference asm("$7");
            register long differenceLow asm("$7");
            register long high asm("$6");
            register long differs asm("$3");

            b = *(u128 *)s1;
            PCPYLD(ones128, ones);
            a = *(u128 *)s2;
            PCPYLD(highs128, highs);
            PSUBW(difference, a, b);
            HIGH64(high, difference);
            LOW64(differenceLow, difference);
            SET(differs, high | differenceLow);
            if (!differs) {
                register u128 nulls asm("$2");
                register long nullsLow asm("$2");
                register long nullsHigh asm("$3");
                register long null asm("$6");
                register long differsNext asm("$9");

                /* The strings are equal up to and including the block at s1. */
            next16:
                a = *(u128 *)s1;
                b = PNOT(a);
                PSUBB(a, a, ones128);
                PAND(a, a, b);
                PAND(nulls, a, highs128);
                HIGH64(nullsHigh, nulls);
                LOW64(nullsLow, nulls);
                null = nullsHigh | nullsLow;
                s1 += 16;
                if (null) {
                    /* matching device: an empty asm that differs from the one below keeps the two returns apart. */
                    USE(null);
                    return 0;
                }
                s2 += 16;
                a = *(u128 *)s1;
                b = *(u128 *)s2;
                PSUBW(difference, a, b);
                HIGH64(high, difference);
                LOW64(differenceLow, difference);
                differsNext = high | differenceLow;
                if (!differsNext)
                    goto next16;
                USE(b);
            }
        } else {
            word2 = *(unsigned long *)s1;
            if (word2 == word1) {
                register unsigned long inverse asm("$8");

            next8:
                word1 = *(unsigned long *)s1;
                inverse = ~word1;
                word1 -= ones;
                word1 &= inverse;
                word1 &= highs;
                s1 += 8;
                if (word1) {
                    __asm__("");
                    return 0;
                }
                s2 += 8;
                word1 = *(unsigned long *)s1;
                word2 = *(unsigned long *)s2;
                if (word2 == word1)
                    goto next8;
                USE(inverse);
            }
        }
    }
    goto test;

next:
    /* matching device: the compiler must not remember the byte at s1, which is read again at "differ". */
    __asm__("" : : : "memory");
    /* c1 = (char)byte, with the other byte read between the two shifts */
    SET(c1, byte << 24);
    byte = *s2;
    c1 >>= 24;
    if (c1 != byte)
        goto differ;
    s1++;
    s2++;
test:
    c1 = *s1;
    __asm__("" : : : "memory"); /* matching device: the same byte is read twice, signed and unsigned. */
    byte = *(unsigned char *)s1;
    if (c1)
        goto next;
    goto end;
differ:
    byte = *(unsigned char *)s1;
end:
    __asm__(""); /* matching device: keeps the next load out of the delay slots of the jumps to this place. */
    c1 = *(unsigned char *)s2;
    return byte - c1;
}
