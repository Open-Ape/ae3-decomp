#include "common.h"

/* Reads a decimal number without sign from a text. */
s32 demoLibrary_parseInt(char *s)
{
    s32 v = 0;
    s32 i = 0;
    while (s[i] != 0) {
        v = v * 10 + s[i] - '0';
        i++;
    }
    return v;
}
