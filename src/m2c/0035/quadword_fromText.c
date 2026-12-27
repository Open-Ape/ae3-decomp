#include "common.h"

typedef long v2di __attribute__((mode(V2DI)));

/* matching device: lbu preserves the high half of the quadword */
static inline u128 ReadByte(u128 dst, const char *s)
{
    __asm__ ("lbu %0,0(%1)" : "+r"(dst) : "r"(s), "m"(*s));
    return dst;
}

/* Packs up to 15 characters of a text into one 16-byte value, so that short names can be compared at once. */
u128 quadword_fromText(const char *s)
{
    /* matching device: partial quadword loads reuse the return register */
    register u128 key asm("v0") = 0;
    register u128 c asm("t6");
    s32 sa;
    if (*s == 0)
        return key;
    key = ReadByte(key, s++);
    c = 0;

    for (sa = 15; sa >= 2; sa--) {
        u128 part;
        s32 value;
        c = ReadByte(c, s);
        /* matching device: align a character for the packed key */
        __asm__ volatile("mtsab %0,0" : : "r"(sa));
        __asm__("or %0,%1,$0" : "=r"(value) : "r"(c));
        if (!value)
            break;
        __asm__ volatile("qfsrv %0,%1,$0" : "=r"(part) : "r"(c));
        key = (u128)__builtin_mips5900_por((v2di)key, (v2di)part);
        /* matching device: preserve the neighboring load and store order. */
        __asm__ volatile("" ::: "memory");
        s++;
    }
    return key;
}
