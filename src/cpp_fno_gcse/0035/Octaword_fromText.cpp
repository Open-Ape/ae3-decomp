/* matching device: folder options -Os -G0 -fno-gcse */
// Octaword_fromText: constructor of a packed 32-byte name (complete-object copy; Octaword_fromText_base is the base-object
// copy).
#include "common.h"

typedef long v2di __attribute__((mode(V2DI)));

extern "C" u128 quadword_fromText(const char *);

struct Name {
    u128 lo, hi;
    Name(const char *);
};

/* matching device: lbu preserves the high half of the quadword */
static inline u128 ReadByte(u128 dst, const char *s)
{
    __asm__ ("lbu %0,0(%1)" : "+r"(dst) : "r"(s), "m"(*s));
    return dst;
}

/* Packs up to 16 characters into the first half; quadword_fromText packs the rest into the second. */
Name::Name(const char *s)
{
    if (!s || !*s) {
        lo = hi = 0;
        return;
    }

    u128 key = 0;
    /* matching device: keep the first byte load separate from the loop. */
    while (0) {}

    key = ReadByte(key, s++);
    u128 c = 0;
    for (s32 sa = 15; sa > 0; --sa) {
        u128 part;
        s32 value;
        c = ReadByte(c, s);
        /* matching device: align a character for the packed key. */
        __asm__ volatile("mtsab %0,0" : : "r"(sa));
        __asm__("or %0,%1,$0" : "=r"(value) : "r"(c));
        if (!value) {
            lo = key;
            hi = 0;
            return;
        }
        __asm__ volatile("qfsrv %0,%1,$0" : "=r"(part) : "r"(c));
        key = (u128)__builtin_mips5900_por((v2di)key, (v2di)part);
        s++;
    }
    lo = key;
    hi = quadword_fromText(s);
}
