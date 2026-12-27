#ifndef GAME_COLLISION_XML_PARSER_H
#define GAME_COLLISION_XML_PARSER_H

/*
 * Reads an XML text and calls a virtual function for each tag and each piece of text (XmlReader_construct_base and following, on top of
 * the library expat). The functions of this base do nothing. The shape files (shapes.cpp) and the effects (effect_data.cpp)
 * have readers of their own below it. The class belongs to the area files.
 */

#include "common.h"

struct XmlParser {
    void *parser;               /* 0x04 */

    XmlParser();
    virtual ~XmlParser();       /* 0x00, 0x04 */
    virtual void onStartTag(const char *tag, const char **attributes);  /* 0x08: name, value, name, value, ... 0 */
    virtual void onEndTag(const char *tag);             /* 0x0C */
    virtual void onText(const char *text, s32 length);  /* 0x10: not closed by a 0; a long text comes in pieces */
    virtual void onComment();           /* 0x14 */
    virtual void onInstruction();       /* 0x18: probably: <? ... ?> */
};

/* Reads a piece of a text; isLast: nothing follows. */
extern "C" s32 XmlReader_parse(XmlParser *self, const char *text, s32 size, s32 isLast);

#endif
