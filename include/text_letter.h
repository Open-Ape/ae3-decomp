#ifndef TEXT_LETTER_H
#define TEXT_LETTER_H

/* The letters of a text (text_panel.h), for C and C++:

     TextLetter    the object of one letter; CSpr_construct is its constructor
     LetterStyle   what the letter is made from. func_001E2BC8 sets the defaults, func_001E612C fills it in for the next
                   letter of a text.
     LetterSprite  the picture of a letter in one frame. func_001E96BC adds an empty one to the list of the frame and
                   func_001DF43C draws it.

   The names are inferred from the functions that read and write the members, above all from func_001E3270, which
   updates a letter in each frame, and func_001E35AC, which makes its sprite. A member without a known meaning is called
   by its offset in the NTSC-U and PAL versions.

   The Japanese version, which is older, lacks what is taken out below. Its colors are 64 bits wide, the single parts of
   the color too, so the members behind them have other offsets there. */

#include "gs_color.h"
#include "text_panel.h"

typedef float TextVector __attribute__((vector_size(16)));

typedef struct LetterSprite {
    s32 effect;             /* how the letter is drawn, for func_001ED15C; 2 at first */
    s32 code;
    void *font;
    s32 field0C;
    f32 x, y;
    f32 width, height;
    f32 scaleX, scaleY;
    s32 z;
    Color color;
    u16 mode;               /* 3: the letter is drawn as effect 3, with its own color */
    TextFlag centred;       /* x is the middle of the letter */
} LetterSprite;

typedef struct LetterStyle {
    char font[0x20];
    s32 column;             /* the number of the letter in its line */
    f32 x, y;
    f32 width, height;
    f32 growX, growY;       /* the size at first, as a part of the full size */
#ifndef VERSION_SCPS_15096
    f32 shift;              /* moves a narrow letter to the middle of its place; not in the Japanese version */
#endif
    Color color;
    s32 fadeIn;             /* 0 or 255 at first; gains the step in each frame, up to the limit */
    s32 fadeInLimit, fadeInStep;
    s16 mode;               /* of the sprite, from 1 to 3; a letter with mode 0 is not drawn */
    TextFlag colored;       /* set with a color of its own, unset with the plain one */
    f32 scaleX, scaleY;
    Color red, green, blue, alpha, q; /* the parts of the color */
    TextFlag blinks;
    TextFlag visible;
    s32 entrance;           /* 0: at its place, 1: from the middle of the screen, 2: from the left, 3: from the right */
    s32 effect;             /* of the sprite */
    s32 motion;
    s32 fadeStart, fadeStep; /* a second fading of the same kind, for the member "fade" of the letter */
    s32 delay;              /* frames until the letter is seen */
} LetterStyle;

typedef struct TextLetter {
    void *table;            /* the virtual functions */
    s32 handle;
    void *children;
    u8 pad0C[8];
    s32 pulse;              /* rises from 0 to 255 again and again if the letter blinks */
    u16 code;
    LetterStyle style;
    TextFlag leaves;        /* the letter fades out and is deleted */
    s32 rest;               /* 255 at first, falls to 0 then */
    f32 opacity;            /* the opacity of the panel */
    struct { TextVector *first, *last, *limit; } moves; /* the sum moves the letter */
    TextFlag centred;       /* the letter has its middle at its place */
    s128 tint, shade;       /* two factors for the color, from the lists of the panel */
    f32 field0F0;           /* 1 at first */
    TextFlag isReading;     /* only seen if readings are switched on (func_001E9518) */
    void **motion;
    TextFlag shown;
    f32 offsetX, offsetY;
    s32 alpha;              /* the product of all factors */
    TextFlag begins;
    s32 fade;
    s128 box;               /* place and size on the screen */
    s32 frame;
#ifndef VERSION_SCPS_15096
    f32 advance;            /* from this letter to the next one, 16 at first; not in the Japanese version */
#endif
} TextLetter;

#endif
