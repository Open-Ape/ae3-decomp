#ifndef TEXT_MESSAGE_H
#define TEXT_MESSAGE_H

/* TextMessage: a place on the screen where one text after another is shown, for C and C++. It keeps the settings of the
   text, TextMessage_showKey and TextMessage_showText make a new label (text_panel.h) from them. TextMessage_construct_base is the constructor.
   The names of the settings are those of the members of TextPanel and TextStyle that they are copied to. */

#include "text_panel.h"

typedef struct TextMessage {
    s128 place;           /* in pixels */
    s128 size;            /* the scale of the letters */
    char styleName[0x20];
    s32 handle;           /* of the label */
    f32 opacity;
    TextFlag stays, instant, fadesIn;
    TextFlag visible;     /* otherwise the label gets black and clear tints */
    TextFlag showsNextPage;
    TextFlag centred;
} TextMessage;

#endif
