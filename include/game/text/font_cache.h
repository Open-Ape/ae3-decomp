#ifndef GAME_TEXT_FONT_CACHE_H
#define GAME_TEXT_FONT_CACHE_H

/*
 * The letters that are kept ready for drawing, and which character set has a letter (src/game/text/font_cache.cpp).
 *
 * The cache is the texture "fontcache" with 512 x 512 pixels, divided into 16 x 16 places for a letter of up to 32 x 32
 * pixels. A letter is copied there when it is drawn for the first time, and its place becomes free when it has not been
 * drawn for ten frames. There is one cache, textSystem_getFontCache returns it.
 */

#include "game/text/font.h"
#include "game/text/fntpkt_types.h"

/* A place of the cache. */
struct CachedLetter {
    s32 lastFrame;              /* 0x00: when it was drawn last */
    u8 isUsed;                  /* 0x04 */
    u16 code;                   /* 0x06 */
    Font *font;                 /* 0x08 */
    s32 column, row;            /* 0x0C: of the place, in the texture */
};                              /* 0x14 */

/* The library's list of the letters whose code gives the same remainder, and the vector of these lists. */
struct CachedLetterList;
struct CachedLetterLists { CachedLetterList **first, **last, **limit; };

struct FontCacheState {
    s32 frame;                  /* 0x00 */
    u8 unknown_04;              /* 0x04: when set, FontCache_afterFrame also calls FontCacheState_doNothingAfterFrame, which is empty */
    CachedLetter letters[16][16]; /* 0x08: row, column */
    s32 nextColumn, nextRow;    /* 0x1408: where the search for a free place goes on */
    Font *unpackedFont;         /* 0x1410: the page that is unpacked at the moment */
    u32 unpackedPage;           /* 0x1414 */
    s32 unknown_1418;
    s32 texture;                /* 0x141C: the number of the texture */
    CachedLetterLists lists;    /* 0x1420: 100 lists; that of a letter has the number code % 100 */
};                              /* 0x142C */

struct FontCache {
    FontCacheState *state;
};

/* The character sets that a font file can have. */
enum CharacterSet {
    CHARACTER_SET_NONE = 0,
    CHARACTER_SET_ISO8859_1 = 1,
    CHARACTER_SET_KOREA_UNICODE = 2,
    CHARACTER_SET_BIG5_UNICODE = 3,
    CHARACTER_SET_GB2312_UNICODE = 4,
    CHARACTER_SET_JIS0208 = 5,
    CHARACTER_SET_FF00_UNICODE = 6,     /* the forms of full width */
    CHARACTER_SET_LIMITED_JIS = 7       /* signs and kana, from 2000 to 30FF */
};

struct MissingLetters { u16 *first, *last, *limit; };
struct CharacterSetList { s32 *first, *last, *limit; };

/* How letters are looked up in the fonts. There is one object (characterSets). */
struct CharacterSets {
    s32 usesRanges;             /* 0x00: 1: a letter is found by the range of its character set (always, but in the Japanese
                                   version); 0: by a table for JIS */
    s32 region;                 /* 0x04 */
    MissingLetters missing;     /* 0x08: the letters that no font had */
    CharacterSetList order;     /* 0x14: all sets, in the order in which a letter is searched */
};                              /* 0x20 */

extern "C" {

void FontCache_construct(FontCache *self);
void FontCache_destruct(FontCache *self);
void FontCache_onInit(FontCache *self);
void FontCache_onExit(FontCache *self);
void FontCache_beforeFrame(FontCache *self);
void FontCache_afterFrame(FontCache *self);
void FontCache_drawLetter(FontCache *self, LetterSprite *sprite, s32 page);     /* "page" of the font has the letter */
void FontCache_unpackPage(FontCache *self, Font *font, u32 page);
u8 FontCache_setAfterFrameSwitch(FontCache *self, s32 on);      /* sets FontCacheState::unknown_04 and returns the old value */
void FontCache_onTestButton(FontCache *self);            /* empty; text_window calls it while bit 9 of D_006496FC is set */

void characterSets_create(s32 usesRanges);
void characterSets_delete();
s32 characterSets_usesRanges();
s32 characterSets_getRegion();
void characterSets_addMissing(s32 code);
/* The set that has a letter, or CHARACTER_SET_NONE. */
u32 characterSets_find(s32 code);
/* The first and the last letter of a set; 0 and 0 for an unknown one. */
void characterSet_getRange(s32 set, u16 *first, u16 *last);
s32 characterSet_fromName(s128 name);
/* A letter as the fonts have it. */
s32 letter_toFontForm(s32 code);

FontCache *textSystem_getFontCache();                     /* the cache */

}

#endif
