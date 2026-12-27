#ifndef GAME_TEXT_TEST_STATES_H
#define GAME_TEXT_TEST_STATES_H

/*
 * Small tools for strings (src/game/text/test_states.cpp). The file also has the last two functions of the stack of states,
 * see stage_text.h.
 */

#include "game/text/library.h"

/* std::vector<std::string>. */
struct TextParts {
    String *first, *last, *limit;
    TextParts();
    TextParts(const TextParts &);
};

extern "C" {
/* The parts of a text between the separators. Empty parts count, but not an empty one at the end. */
TextParts text_split(String &text, u8 separator);
/* The value of all decimal digits in the text; other letters are skipped. The text is turned round. No callers. */
s32 text_toNumber(String *text);
/* Changes "text" too. No callers. */
String text_replaceAll(String &text, const String &from, const String &to);
String text_toUpper(const String &text);        /* no callers */
String text_toLower(const String &text);
}

#endif
