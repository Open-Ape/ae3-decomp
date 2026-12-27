/*
 * Reads the name of a variable. It stands alone because it matches only with -fno-gcse.
 */
#include "game/system/variables.h"

struct Name : simd::Octaword {
    Name(const char *text);     /* Octaword_fromText */
};

static inline bool isSpace(char c)
{
    bool result = false;
    if (c == ' ' || c == '\t' || c == '\n')
        result = true;
    return result;
}

static inline const char *skipSpaces(const char *text)
{
    while (isSpace(*text))
        ++text;
    return text;
}

/* Reads a word, of which the first 31 characters count. Returns the place behind it, or 0 if the text ends in the middle of it: a
 * value has to follow. A longer word is not read to its end, and the rest of it is taken for the value. */
extern "C" const char *readName(const char *text, simd::Octaword *out)
{
    char word[32];
    text = skipSpaces(text);
    word[31] = 0;
    for (s32 i = 0; i < 31; i++) {
        s32 c = *(const u8 *)text;
        if (isSpace(c)) {
            word[i] = 0;
            break;
        }
        if (!(s8)c)
            return 0;
        /* matching device: the character is kept as it was read. */
        asm("" : "+r"(c));
        word[i] = c;
        text++;
    }
    *out = Name(word);
    return text;
}
