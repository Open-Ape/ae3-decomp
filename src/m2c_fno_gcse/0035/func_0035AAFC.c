/* matching device: folder options -Os -G0 -fno-gcse */
#include "common.h"

typedef long v2di __attribute__((mode(V2DI)));

/* matching device: lbu preserves the high half of the quadword */
static inline u128 ReadByte(u128 dst, const char *s)
{
    __asm__ ("lbu %0,0(%1)" : "+r"(dst) : "r"(s), "m"(*s));
    return dst;
}

u128 func_0035A17C(const char *);

void func_0035AAFC(u128 *out, const char *s)
{
    u128 key, c;
    s32 sa;
    if (!s || !*s) {
        out[0] = out[1] = 0;
        return;
    }

    key = 0;
    /* matching device: keep the first byte load separate from the loop. */
    while (0) {}

    key = ReadByte(key, s++);
    c = 0;
    for (sa = 15; sa > 0; --sa) {
        u128 part;
        s32 value;
        c = ReadByte(c, s);
        /* matching device: align a character for the packed key. */
        __asm__ volatile("mtsab %0,0" : : "r"(sa));
        __asm__("or %0,%1,$0" : "=r"(value) : "r"(c));
        if (!value) {
            out[0] = key;
            out[1] = 0;
            return;
        }
        __asm__ volatile("qfsrv %0,%1,$0" : "=r"(part) : "r"(c));
        key = (u128)__builtin_mips5900_por((v2di)key, (v2di)part);
        s++;
    }
    out[0] = key;
    out[1] = func_0035A17C(s);
}
