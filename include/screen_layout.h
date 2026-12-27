#ifndef SCREEN_LAYOUT_H
#define SCREEN_LAYOUT_H

/* Places and sizes on the screen. The menus are laid out for a screen of 512 x 448 pixels. The later versions fit them
   to a screen of another height; the Japanese version, which is older, does not.

     PLACE_LABEL(label, position)   puts a text at a place in pixels, a vector
     PLACE_TEXT(label, x, y)        the same with two numbers; the later versions turn them into parts of the screen
     fitHeight(picture)             fits the width and the height of a picture (only for C++)

   A label is what SHandle_h2p gives for the handle of a text (text_panel.h). */

#include "common.h"
#include "m2c_ee_packed.h"

#ifdef __cplusplus
extern "C" {
#define NO_EXCEPTION throw()
#else
#define NO_EXCEPTION
#endif

extern s32 pictureHeight; /* the height of the screen in pixels */

#ifdef VERSION_SCPS_15096
void TextLabel_setPlace(void *label, s128 position) NO_EXCEPTION;
#define SET_LABEL_PLACE(label, position, fitted) TextLabel_setPlace((void *)(label), (s128)(position))
#else
/* With "fitted" set the position is one of the real screen. Otherwise TextLabel_setPlace fits it to a European screen. */
void TextLabel_setPlace(void *label, s128 position, u8 fitted) NO_EXCEPTION;
#define SET_LABEL_PLACE(label, position, fitted) TextLabel_setPlace((void *)(label), (s128)(position), fitted)
#endif
void TextLabel_setScreenPlace(void *label, s128 position) NO_EXCEPTION; /* takes parts of the screen, from 0 to 1 */

#undef NO_EXCEPTION
#ifdef __cplusplus
}
#endif

#define PLACE_LABEL(label, position) SET_LABEL_PLACE(label, position, 0)

/* The low pair is packed first here, unlike in m2c_ee_vec4_bits. */
static inline s128 labelPosition(f32 x, f32 y)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(1.0f, 1.0f);
    return m2c_ee_ppacw(zw, xy);
}

/* PLACE_TEXT with another function that makes the vector. */
#ifdef VERSION_SCPS_15096
#define PLACE_TEXT_WITH(vector, label, x, y) PLACE_LABEL(label, vector(x, y))
#else
#define PLACE_TEXT_WITH(vector, label, x, y) \
    TextLabel_setScreenPlace((void *)(label), (s128)vector((x) * (1.0f / 512.0f), (y) * (1.0f / 448.0f)))
#endif
#define PLACE_TEXT(label, x, y) PLACE_TEXT_WITH(labelPosition, label, x, y)

#ifdef __cplusplus
/* A picture is any class with the members width and height. */
template <class Picture>
static inline void fitHeight(Picture *picture)
{
#ifndef VERSION_SCPS_15096
    f32 height = pictureHeight;
    picture->width = picture->width * height * (1.0f / 448.0f);
    picture->height = picture->height * height * (1.0f / 448.0f);
#endif
}
#endif

#endif
