#include "common.h"

/* Splits a line in place at spaces and tabs. Returns the number of words, at most max. */
extern "C" s32 func_00274B90(char *text, char **words, s32 max)
{
    s32 count = 0;
    u8 first;

    /* The first character is read unsigned here and signed everywhere else. */
    while ((first = *(u8 *)text) != 0) {
        for (s8 c = first; c == ' ' || c == '\t'; c = *text)
            ++text;
        if (!*text)
            break;
        *words++ = text;
        ++count;
        while (*text && *text != ' ' && *text != '\t')
            ++text;
        if (*text)
            *text++ = 0;
        if (count == max)
            break;
    }
    return count;
}
