#ifndef GAME_TEXT_FONT_H
#define GAME_TEXT_FONT_H

/*
 * A font. Its file (*.apefnt) has the pictures of the letters, one bit for each pixel, in pages that are packed one by one.
 * font_loader reads the files. font_cache unpacks a page when one of its letters is needed and copies the letter to the
 * texture from which all letters are drawn.
 */

#include "game/types.h"

/* For which part of the world the fonts are (characterSets_getRegion). */
enum {
    FONT_REGION_JAPAN = 0,      /* the languages 0 and 1 */
    FONT_REGION_WEST = 2,       /* the languages 2 to 13 */
    FONT_REGION_KOREA = 3       /* the language 14 */
};

/* What a font file begins with. */
struct FontHeader {
    u8 unknown_00[0x20];
    s128 characterSet;          /* 0x20: "JIS0208" and so on, see characterSet_fromName */
    s32 letterWidth;            /* 0x30: in pixels */
    s32 letterHeight;           /* 0x34 */
    u8 unknown_38[8];
    s32 pageWidth;              /* 0x40: in pixels, which are bits */
    s32 pageHeight;             /* 0x44 */
    s32 pageCount;              /* 0x48 */
};

/* A packed page. The data begins with its size after unpacking. */
struct PackedPage {
    s32 *data;
    s32 size;
};

struct PackedPages { PackedPage *first, *last, *limit; };       /* a vector of the C++ library */

struct Font {
    void *drawnLetters;         /* 0x00: the letters of this frame, a list for each page */
    s32 lettersPerPage;         /* 0x04 */
    s32 columns;                /* 0x08: letters side by side in a page */
    s32 rows;                   /* 0x0C */
    PackedPages pages;          /* 0x10 */
#ifndef VERSION_SCPS_15096
    void *metrics;              /* 0x1C: the widths of the letters; from here on 4 bytes less in the Japanese version */
#endif
    s32 number;                 /* 0x20: counts the fonts in the order in which they were loaded */
    void *file;                 /* 0x24 */
    FontHeader *header;         /* 0x28: the same address */
    char *name;                 /* 0x2C: a string of the C++ library, the name of the file */
};                              /* 0x30 */

#endif
