#ifndef GAME_TEXT_COMMAND_H
#define GAME_TEXT_COMMAND_H

/* TextCommand: one step of a text on the screen (fntpkt_types.h), for C and C++. CRichTextElement_construct is its constructor and
   TextLabel_readFilePart makes the commands of a text. The names rest on TextLabel_stepCommand, which carries the commands out:

     1  show letters                                    6  the tag <face>: show the face of the one who speaks
     3  let the letters blink from here on              7  the tag <tag>: tell a word to all that listen
     4  change the color                                8  the tag <3dc>
     5  only seen to be skipped                         9  show the reading above a word

   TextLabel_stepCommand has no case for type 2. */

#include "gs_color.h"

/* TextCommand::type */
enum {
    TEXT_COMMAND_LETTERS = 1,
    TEXT_COMMAND_2 = 2,         /* nothing carries it out: a text with one does not go on */
    TEXT_COMMAND_BLINK = 3,
    TEXT_COMMAND_COLOR = 4,
    TEXT_COMMAND_5 = 5,         /* skipped */
    TEXT_COMMAND_FACE = 6,
    TEXT_COMMAND_TAG = 7,
    TEXT_COMMAND_3DC = 8,
    TEXT_COMMAND_READING = 9
};

typedef struct TextCommand {
    s32 type;
    char *letters; /* for type 1: the text; CRichTextElement_setLetters sets it */
    Color color;   /* for type 4 */
    s32 value;     /* 10 at first */
    char *word;    /* a string of the C++ library: what follows the name of a tag */
} TextCommand;

#endif
