#ifndef GAME_SYSTEM_HELPERS_H
#define GAME_SYSTEM_HELPERS_H

#include "common.h"

/*
 * A list of flags that the tables of the game write as letters. Each flag is one Japanese letter (3 bytes in UTF-8): a column
 * holds the letters of all flags that are set, and the constructor gets all letters that there are, the one for bit 0 first.
 * Attributes of the ground, of objects and of motions are written this way.
 */
struct LetterFlags {
    s32 count;                  /* 0x0 */
    u32 *letters;               /* 0x4: the three bytes of each letter, the first one on top, 0 in the lowest byte */

    LetterFlags(const char *letters);
    ~LetterFlags();
};

/* sizeof is 8. */

/* "month/day", or "day/month" if the language is European. "???" if one of them is 0. */
struct DateText {
    char text[8];

    DateText(int month, int day);
};

extern "C" {
/* The bits of the letters in a text. Letters that are not in the list are ignored. */
u32 LetterFlags_parse(LetterFlags *self, const char *text);

/* A time as a number of pictures (60 or 50 in a second), without the fraction. */
s32 secondsToFrames(f32 seconds);
}

#endif
