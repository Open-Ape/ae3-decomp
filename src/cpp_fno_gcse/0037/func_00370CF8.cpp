/* matching device: -fno-gcse preserves the instruction order. */
#include "common.h"

static inline bool Space(char c)
{
    bool result = 0;
    if (c == ' ' || c == '\t' || c == '\n')
        result = 1;
    return result;
}

struct Name {
    u128 a, b;
    Name(const char *) throw();
};

static inline const char *Skip(const char *q)
{
    while (Space(*q))
        ++q;
    return q;
}

extern "C" const char *func_00370CF8(const char *p, Name *out)
{
    char buf[32];
    p = Skip(p);
    buf[31] = 0;
    for (s32 i = 0; i < 31; i++) {
        s32 c = *(const u8 *)p;
        if (Space(c)) {
            buf[i] = 0;
            break;
        }
        if (!(s8)c)
            return 0;
        /* matching device: constrain the lifetime of c. */
        __asm__("" : "+r"(c));
        buf[i] = c;
        p++;
    }
    *out = Name(buf);
    return p;
}
