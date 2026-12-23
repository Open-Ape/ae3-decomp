#ifndef TEXT_COMMAND_H
#define TEXT_COMMAND_H

/* TextCommand: one step of a text on the screen (text_panel.h), for C and C++. func_001F0430 is its constructor and
   func_001E53D8 makes the commands of a text. The names rest on func_001E68B4, which carries the commands out:

     1  show letters                                    6  the tag <face>: show the face of the one who speaks
     3  let the letters blink from here on              7  the tag <tag>: tell a word to all that listen
     4  change the color                                8  the tag <3dc>
     5  only seen to be skipped                         9  show the reading above a word

   func_001E68B4 has no case for type 2. */

#include "gs_color.h"

typedef struct TextCommand {
    s32 type;
    char *letters; /* for type 1: the text; func_001F04C4 sets it */
    Color color;   /* for type 4 */
    s32 value;     /* 10 at first */
    char *word;    /* a string of the C++ library: what follows the name of a tag */
} TextCommand;

#endif
