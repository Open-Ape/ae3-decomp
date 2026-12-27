#ifndef GAME_TEXT_TAGS_H
#define GAME_TEXT_TAGS_H

/*
 * Two things that a text on the screen needs (src/game/text/tags.cpp):
 *
 * The metrics of the letters (letterMetrics_...): how wide each letter is, so that a proportional text can be set. They come
 * from a table in the font; for some letters the program has its own. The Japanese version has none of this, there each
 * letter is as wide as the others.
 *
 * The handlers of tags (tags_...). A tag is a command in the middle of a text, such as "stop" or a word with a parameter
 * behind a %. Other parts of the program derive a class from TagHandler, give it the word for which it stands and add an
 * object of it with tags_addHandler. When a label reaches a tag, it calls tags_prepare and then tags_handle; it may go on if
 * all handlers agree, and tags_getResult tells it whether one of them wants something else.
 *
 * "StopTagHandler" is an original name; that of the base class follows it.
 */

#include "game/text/library.h"

/* The metrics of one letter, in 1/32 of the units of a font. Behind a letter the text goes on after right - left + width. */
struct LetterMetrics {
    s32 right;
    s32 unknown_04[3];
    s32 width;                      /* 0x10 */
    s32 left;                       /* 0x14: how far the picture is moved to the left */

    static void *operator new(u32 size) { return _Znwj(size); }
};                                  /* 0x18 */

struct FontLetter {
    s32 code;
    LetterMetrics metrics;
};                                  /* 0x1C */

/* The table of the metrics in a font. A letter has the place of its code less 0x1D. */
struct FontMetrics {
    u32 magic;                      /* 0x00: 0x12345678 */
    u32 count;
    u8 unknown_08[8];
    FontLetter letters[1];          /* 0x10 */
};

/* The word of a handler, and whether it is still busy. */
struct TagWord {
    String word;                    /* 0x00 */
    bool isBusy;                    /* 0x04 */

    TagWord() : isBusy(false) {}
    static void *operator new(u32 size) { return _Znwj(size); }
};                                  /* 0x08 */

struct TagHandler {
    TagWord *tag;                   /* 0x04 */
    simd::Octaword name;            /* 0x10: "noname" at first; tags_findHandler looks for it */

    /* A name that the label has got from its owner, just before a tag is handled. The handler for voices chooses the volume
     * by it. */
    virtual void prepare(simd::Octaword listener);
    /* Handles a tag. Returns whether the text may go on. */
    virtual s32 run(const char *text) = 0;      /* 0x04 */
    virtual void onTextEnd(simd::Octaword message); /* 0x08: a label is deleted */
    virtual void updateBusy();                  /* 0x0C: may call TagHandler_setBusy */
    virtual ~TagHandler();                      /* 0x10 */
};                                  /* 0x30 */

/* The tag "stop": the text ends here. */
struct StopTagHandler : TagHandler {
    virtual s32 run(const char *text);
    virtual ~StopTagHandler();
};

extern "C" {

/* Metrics of the letters. */
void letterMetrics_create();
void letterMetrics_delete();
void letterMetrics_reset(LetterMetrics *);
LetterMetrics *letterMetrics_get(u16 index, FontMetrics *font);     /* 0 if the font has no such letter */
LetterMetrics *letterMetrics_findDefault(u16 index);                /* for a letter without metrics; 0 if there are none */
void letterMetrics_setDefault(u16 index, const LetterMetrics *);
void letterMetrics_setWidthFactor(u16 index, f32 factor);
void letterMetrics_addException(s32 code, const LetterMetrics &);
void letterMetrics_setForFont(const char *fileName);

/* One handler. */
void TagHandler_construct_base(TagHandler *);
void TagHandler_construct(TagHandler *);
void TagHandler_setTag(TagHandler *, const char *word);
void TagHandler_clearBusy(TagHandler *);
void TagHandler_setBusy(TagHandler *, s32 isBusy);
u8 TagHandler_isBusy(TagHandler *);
s32 TagHandler_handle(TagHandler *, const char *text);
void TagHandler_prepare(TagHandler *, simd::Octaword listener);
void TagHandler_onTextEnd(TagHandler *, simd::Octaword message);
void StopTagHandler_construct_base(StopTagHandler *);
void StopTagHandler_construct(StopTagHandler *);

/* All handlers. */
void tags_addHandler(TagHandler *);
void tags_removeHandler(TagHandler *);
void tags_deleteHandlers();
TagHandler *tags_findHandler(simd::Octaword name);                  /* 0 if there is none */
void tags_clearBusy();
void tags_prepare(simd::Octaword listener);
s32 tags_handle(const char *text);                                  /* 0 if one of them says that the text must not go on */
s32 tags_onTextEnd(simd::Octaword message);                         /* returns how many there are */
void tags_setResult(simd::Octaword result);
simd::Octaword tags_getResult();                                    /* "tagstop" ends the text */

}

#endif
