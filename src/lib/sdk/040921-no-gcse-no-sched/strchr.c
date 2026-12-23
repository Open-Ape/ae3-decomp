/* strchr: newlib's strchr with the SDK's 16-byte loop. A 16-byte aligned string is searched 16 bytes at a time, an
   8-byte aligned one 8 bytes at a time, both until a block holds the character or the end; the rest is done byte by
   byte. */
#include "common.h"

/* matching device: the empty asm keeps a result in the register named for its variable. */
#define SET(d, value) __asm__("" : "=r"(d) : "0"(value))
/* matching device: an empty asm that only uses a value, so that it stays in its register up to this point. */
#define USE(value) __asm__("" : : "r"(value))
/* matching device: the 64-bit masks are built with shifts; as plain constants this compiler loads them from memory. */
#define MASK(d, word, half) \
    (__extension__({ SET(d, word); SET(d, (d) << 16); SET(d, (d) | (half)); SET(d, (d) << 16); SET(d, (d) | (half)); }))
#define ONES(d) MASK(d, 0x01010101, 0x0101)
#define HIGHS(d) MASK(d, (int)0x80808080, 0x8080)

/* matching device: one-instruction helpers for the 128-bit operations. HIGH64 takes the high half of a register; the
   other half of its result, from the last operand, is not used. */
#define PSUBB(d, a, b) __asm__("psubb %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PAND(d, a, b) __asm__("pand %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PXOR(d, a, b) __asm__("pxor %0,%1,%2" : "=r"(d) : "r"(a), "r"(b))
#define PNOT(d, a) __asm__("pnor %0,$0,%1" : "=r"(d) : "r"(a))
#define PCPYLD(d, a) __asm__("pcpyld %0,%1,%1" : "=r"(d) : "r"(a))
#define HIGH64(d, a, other) __asm__("pcpyud %0,%1,%2" : "=r"(d) : "r"(a), "r"(other))
/* LOW64 keeps the low half of a 128-bit value in place. */
#define LOW64(d, a) __asm__("" : "=r"(d) : "0"(a))

char *strchr(const char *s, int ch)
{
    /* matching device: fixed registers here and below; several variables take turns in one register. */
    register unsigned long c asm("$5") = (unsigned char)ch;
    register unsigned long byte asm("$2");
    register unsigned long last asm("$3");
    register char *result asm("$2");
    register int misaligned asm("$2") = (int)s & 7;

    if (!misaligned) {
        register unsigned long ones asm("$6");
        register unsigned long highs asm("$8");
        register unsigned long chars asm("$7"); /* c in each of the eight bytes */
        register unsigned long pair asm("$10");
        register unsigned long quad asm("$2");
        register unsigned long shifted asm("$3");
        register int low asm("$3");

        shifted = c << 8;
        ONES(ones);
        pair = shifted + c;
        low = (int)s & 15;
        quad = pair << 16;
        HIGHS(highs);
        SET(quad, quad + pair);
        SET(pair, quad << 32);
        chars = quad + pair;
        if (!low) {
            register u128 v asm("$9");
            register u128 ones128 asm("$10");
            register u128 highs128 asm("$6");
            register u128 chars128 asm("$8");
            register u128 x asm("$2");
            register u128 y asm("$3");
            register u128 null asm("$2");
            register long nullLow asm("$2");
            register long nullHigh asm("$3");
            register u128 match asm("$3");
            register long matchLow asm("$3");
            register long matchHigh asm("$2");

            goto first16;
        next16:
            s += 16;
        first16:
            /* matching device: the extra inputs keep the sum above from being made in one of their registers. */
            __asm__("" : "=r"(chars) : "0"(chars), "r"(pair), "r"(quad));
            v = *(u128 *)s;
            PCPYLD(ones128, ones);
            PNOT(y, v);
            PSUBB(x, v, ones128);
            PCPYLD(highs128, highs);
            PAND(x, x, y);
            PCPYLD(chars128, chars);
            PAND(null, x, highs128);
            HIGH64(nullHigh, null, chars);
            LOW64(nullLow, null);
            SET(nullHigh, nullLow | nullHigh);
            if (nullHigh)
                goto bytes;
            /* The 128-bit masks have taken the registers of the 64-bit ones, which are made again for the next turn. */
            PXOR(x, v, chars128);
            PSUBB(y, x, ones128);
            PNOT(x, x);
            HIGHS(highs);
            PAND(y, y, x);
            PAND(match, y, highs128);
            ONES(ones);
            HIGH64(matchHigh, match, c);
            LOW64(matchLow, match);
            SET(matchLow, matchHigh | matchLow);
            if (!matchLow)
                goto next16;
            USE(matchLow);
        } else {
            register unsigned long v asm("$9");
            register unsigned long x asm("$2");
            register unsigned long y asm("$3");
            register unsigned long ones2 asm("$9");
            register unsigned long w asm("$6");

            __asm__("" : "=r"(chars) : "0"(chars), "r"(pair), "r"(quad));
            v = *(unsigned long *)s;
            y = ~v;
            x = v - ones;
            SET(x, x & y);
            SET(x, x & highs);
            if (x)
                goto bytes;
            SET(x, v ^ chars);
            y = x - ones;
            x = ~x;
            SET(y, y & x);
            SET(y, y & highs);
            if (y)
                goto bytes;
            ones2 = ones;
        next8:
            s += 8;
            w = *(unsigned long *)s;
            x = w - ones2;
            y = ~w;
            SET(x, x & y);
            SET(x, x & highs);
            if (x)
                goto unaligned;
            x = w ^ chars;
            y = ~x;
            USE(w);
            x -= ones2;
            SET(x, x & y);
            SET(x, x & highs);
            if (!x)
                goto next8;
            USE(x);
        }
        goto bytes;
    }
    goto unaligned;

next:
    if (byte == c)
        goto found;
    s++;
unaligned:
    __asm__(""); /* matching device: keeps the next load out of the delay slots of the jumps to "unaligned". */
bytes:
    byte = *(unsigned char *)s;
    if (byte)
        goto next;
    __asm__(""); /* matching device: keeps the next load out of the branch's delay slot. */
found:
    /* Either c was found or this is the end, which counts as found when c is 0. */
    last = *(unsigned char *)s;
    result = 0;
    USE(result);
    last ^= c;
    USE(c);
    if (!last)
        result = (char *)s;
    return result;
}
