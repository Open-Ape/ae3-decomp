#include "common.h"

static inline bool Space(char c)
{
    bool result = 0;
    if (c == ' ' || c == '\t' || c == '\n')
        result = 1;
    return result;
}

static inline const char *Skip(const char *q)
{
    while (Space(*q))
        ++q;
    return q;
}

extern "C" const char *func_00370DEC(const char *p, u32 *out)
{
    u32 value = 0;
    p = Skip(p);
    while (!Space(*p)) {
        char c = *p;
        if (c >= '0' && c <= '9')
            value = (value << 4) + (c - '0');
        else if (c >= 'a' && c <= 'f')
            value = (value << 4) + (c - 'a') + 10;
        else if (c >= 'A' && c <= 'F')
            value = (value << 4) + (c - 'A') + 10;
        else if (!c)
            break;
        else
            return 0;
        p++;
    }
    *out = value;
    return p;
}
