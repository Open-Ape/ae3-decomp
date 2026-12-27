#ifndef GAME_TEXT_TEXT_MOTION_H
#define GAME_TEXT_TEXT_MOTION_H

/*
 * How the letters of a text appear, and how one letter is drawn (src/game/text/text_motion.cpp).
 *
 * LetterMotion moves and stretches a letter in its first frames. The style of the text in font_desc.exdb names the kind; a letter
 * (CSpr) of such a text makes its own LetterMotion, updates it in each frame and takes scale, offset and opacity from its state.
 *
 * LetterEffects says how often and where the picture of a letter is drawn: the outline of the usual letters is eight dark
 * copies around it. There is one object for all texts; the font (FontCache_drawLetter) asks it for each letter.
 */

#include "game/types.h"

extern "C" void *_Znwj(u32) throw();

/* The kinds of motions, with their names in font_desc.exdb. */
enum {
    LETTER_MOTION_NONE = 0,             /* "NON" */
    LETTER_MOTION_NORMAL_SPAWN = 1,
    LETTER_MOTION_CROSS_SPAWN = 2,
    LETTER_MOTION_SIDE_ZOOM = 3,
    LETTER_MOTION_GETU = 4,
    LETTER_MOTION_SIDE_ZOOM_SMALL = 5,
    LETTER_MOTION_SCALE_IN = 6
};

/* What a motion does with its letter at present. */
struct MotionState {
    simd::Vector scale;                 /* 0x00: x and y, 1.0 at first */
    simd::Vector offset;                /* 0x10: x and y, in pixels */
    s32 column;                         /* 0x20: the number of the letter in its line; the letter sets it */
    f32 opacity;                        /* 0x24: 1.0; no motion changes it */
    u8 unknown_28[8];
    s32 kind;                           /* 0x30 */
    s32 frame;                          /* 0x34: frames since the letter was made */
    s32 phase;                          /* 0x38: 0 before the first frame, then 1; 2 when LETTER_MOTION_SCALE_IN has ended */
    f32 stretch;                        /* 0x3C: the width; for most kinds the height is 1 / stretch */
    f32 stretchSpeed;                   /* 0x40: for LETTER_MOTION_NORMAL_SPAWN */
    f32 amount;                         /* 0x44: for NORMAL_SPAWN how many pixels the letter is above its place, at first below 0;
                                         * for SIDE_ZOOM and GETU a factor that falls to 1 */
    f32 unknown_48;

    void begin(f32 zero)
    {
        frame = 0;
        phase = 0;
        unknown_48 = zero;
        amount = zero;
        stretchSpeed = zero;
        stretch = zero;
    }
};                                      /* 0x50 */

struct LetterMotion {
    MotionState *state;
};

/* The effects with which a letter can be drawn (LetterSprite::effect). */
enum {
    LETTER_EFFECT_ADDED = 0,            /* its light is added to the picture */
    LETTER_EFFECT_ADDED_WITH_SHADOW = 1, /* the same, over a copy that darkens the picture, 2 pixels to the right and below */
    LETTER_EFFECT_OUTLINE = 2,          /* over eight copies in the color of the shadow; the usual one */
    LETTER_EFFECT_DARKENED = 3          /* its light is taken away from the picture: for black letters */
};

/* How the GS mixes a letter with the picture: values of its register ALPHA_1. */
enum {
    BLEND_SUBTRACT = 0x42,              /* picture - letter * opacity */
    BLEND_MIX = 0x44,                   /* the letter covers the picture by its opacity */
    BLEND_ADD = 0x48                    /* picture + letter * opacity */
};

struct LetterCopy;
extern "C" void LetterCopy_construct(LetterCopy *) throw();

/* One of the pictures of which a letter consists. */
struct LetterCopy {
    u64 color;                          /* 0x00 */
    u8 hasColor;                        /* 0x08: otherwise it has the color of the letter */
    u64 blend;                          /* 0x10 */
    f32 x, y;                           /* 0x18: how far it is moved, in pixels */

    LetterCopy() { LetterCopy_construct(this); }
};                                      /* 0x20 */

struct LetterEffectTable {
    LetterCopy outline[9];              /* 0x000 */
    LetterCopy added[1];                /* 0x120 */
    LetterCopy addedWithShadow[2];      /* 0x140 */
    LetterCopy darkened[1];             /* 0x180 */

    LetterEffectTable();
    void makeOutline();
    static void *operator new(u32 size) { return _Znwj(size); }
};                                      /* 0x1A0 */

struct LetterEffects {
    LetterEffectTable *table;
};

extern "C" {
extern LetterEffects *letterEffects;    /* 0 until it is made */

void LetterMotion_construct(LetterMotion *, s32 kind);
void LetterMotion_destruct(LetterMotion *);
void LetterMotion_setKind(LetterMotion *, s32 kind);
void LetterMotion_update(LetterMotion *);
MotionState *LetterMotion_getState(LetterMotion *);
s32 letterMotion_findKind(simd::Octaword name);     /* LETTER_MOTION_NONE for an unknown name */

void letterEffects_create();
void letterEffects_delete();
LetterCopy *LetterEffects_get(LetterEffects *, s32 effect, s32 *count);
void LetterCopy_setColor(LetterCopy *, u64 color);
u64 LetterCopy_getColor(LetterCopy *, u64 letterColor);
}

#endif
