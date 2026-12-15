#include "common.h"

extern char *strchr(const char *, s32);

s32 func_001659B8(const char *src, char *dst, const char *delims)
{
    s32 n = 0;
    s32 got = 0;
    s8 c;

    for (;;) {
        c = *src++;
        if (c == 0) {
            break;
        }
        if (c == ' ' || c == '\t' || (delims != NULL && strchr(delims, c) != NULL)) {
            if (got) {
                break;
            }
        } else {
            *dst++ = c;
            got = 1;
        }
        n++;
    }
    *dst = 0;
    return n;
}
