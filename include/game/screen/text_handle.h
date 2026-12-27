#ifndef GAME_SCREEN_TEXT_HANDLE_H
#define GAME_SCREEN_TEXT_HANDLE_H

#include "game/types.h"
#include "m2c_ee_packed.h"

/*
 * A text on the screen, held by a handle. The text itself is a TextLabel (text_panel.h) in the tree of all texts. It can go away by
 * itself; then it takes its number out of the list of handles, and the holder must ask with exists before he uses it.
 */
struct TextHandle {
    s32 id;

    TextHandle() : id(0) {}
};

extern "C" {
s32 SHandle_isAlive(s32 handle);      /* whether there is still an object with this handle */
void *SHandle_h2p(s32 handle);    /* the object */
void CTask_kill(void *object);   /* removes it and what it contains */

/* Functions of TextLabel. A color is red, green, blue, alpha; the text takes it in a number of seconds. */
void TextLabel_allowMoving(void *label);    /* its place can be changed at any time from now on */
void TextLabel_fadeShade(void *label, f32 red, f32 green, f32 blue, f32 alpha, f32 seconds, u32 shade);
void TextLabel_fadeTint(void *label, f32 red, f32 green, f32 blue, f32 alpha, f32 seconds, u32 tint);
void TextLabel_setStays(void *label, s32 stays);     /* it does not go on after its last letter */
void TextLabel_setCentred(void *label, s32 centred);   /* the place is the middle of each line */
void TextLabel_setInstant(void *label, s32 instant);   /* all letters come at once */
void TextLabel_setFadesIn(void *label, s32 fadesIn);   /* each letter is transparent at first */
void TextLabel_setScreenPlace(void *label, u128 place);    /* x and y in parts of the screen: 0, 0 is the upper left corner, 1, 1 the lower right */
void TextLabel_setScale(void *label, u128 size);     /* x and y: scale of the letters */
}

/* The last of the three tints and shades of a text. Here it hides a text: in the color 0 nothing is seen. */
enum { TINT_OF_VISIBILITY = 2 };

static inline bool exists(const TextHandle &text)
{
    return (u8)SHandle_isAlive(text.id);
}

static inline void *labelOf(const TextHandle &text)
{
    return SHandle_h2p(text.id);
}

static inline void removeText(const TextHandle &text)
{
    if (exists(text))
        CTask_kill(labelOf(text));
}

/* 1 shows a text, 0 hides it. */
static inline void setVisibility(void *label, f32 visibility)
{
    TextLabel_fadeTint(label, visibility, visibility, visibility, visibility, 0.0f, TINT_OF_VISIBILITY);
    TextLabel_fadeShade(label, visibility, visibility, visibility, visibility, 0.0f, TINT_OF_VISIBILITY);
}

static inline void showText(const TextHandle &text, bool shown)
{
    if (shown) {
        if (exists(text))
            setVisibility(labelOf(text), 1.0f);
    } else {
        if (exists(text))
            setVisibility(labelOf(text), 0.0f);
    }
}

/* Four floats as one 128-bit integer. The low pair is packed first. */
static inline u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = m2c_ee_ppacw_bits(y, x);
    u128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

#endif
