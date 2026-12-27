#ifndef GAME_TEXT_BITMAP_TAG_H
#define GAME_TEXT_BITMAP_TAG_H

/*
 * The pictures of the buttons in a text (src/game/text/bitmap_tag.cpp).
 *
 * The tag "bitmap" with the name of a button, such as "bitmap%cross", puts a picture of the button into the text. The handler
 * only notes what is wanted. The label then sets a letter with a code of its own, and when the letter is drawn, the font
 * takes the picture in place of a letter of its texture.
 */

#include "game/text/tags.h"

/* The codes of the letters that are pictures. */
enum {
    LETTER_TRIANGLE = 0xFFEB,
    LETTER_SQUARE = 0xFFEC,
    LETTER_CIRCLE = 0xFFED,
    LETTER_CROSS = 0xFFEE
};

struct Button {
    simd::Octaword name;            /* 0x00 */
    s16 letter;                     /* 0x20 */
};

struct ButtonPicture {
    bool isWanted;                  /* 0x00: the label has not set the letter yet */
    Button button;                  /* 0x10 */
};

struct BitmapTagHandler : TagHandler {
    virtual s32 run(const char *text);
    virtual ~BitmapTagHandler();
};

extern "C" {
void BitmapTagHandler_construct_base(BitmapTagHandler *);
void BitmapTagHandler_construct(BitmapTagHandler *);

ButtonPicture *buttonPicture_get();
/* The picture for a letter; 0 if the code is not that of a button. The first parameter is not used. */
s32 ButtonPicture_getTexture(ButtonPicture *, u32 letter);
}

#endif
