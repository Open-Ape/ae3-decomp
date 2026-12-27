#include "common.h"

typedef struct { u128 lo, hi; } Name;
extern const char D_007131B0[], D_007131B8[], D_007131C0[], D_007131C8[];
extern const char *D_00697D00[], *D_00697D08[];
s32 sprintf(char *, const char *, ...);

/* The format takes a prefix and three optional parts. Nonempty parts get a separator. */
Name *playerFile_make(Name *out, const char *prefix, s32 i, s32 j, const char *suffix)
{
    out->lo = 0;
    out->hi = 0;
    if (!prefix)
        prefix = D_007131B0;
    const char *a = i != -1 ? D_00697D00[i] : D_007131B8;
    const char *b = j != -1 ? D_00697D08[j] : D_007131B8;
    if (!suffix)
        suffix = D_007131B8;
    const char *sep = D_007131C0;
    const char *empty = D_007131B8;
    sprintf((char *)out, D_007131C8, prefix,
        *a ? sep : empty, a,
        *b ? sep : empty, b,
        *suffix ? sep : empty, suffix);
    return out;
}
