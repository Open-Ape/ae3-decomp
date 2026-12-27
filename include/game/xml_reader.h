#ifndef GAME_XML_READER_H
#define GAME_XML_READER_H

#include "common.h"

/*
 * Reads an XML text with expat. A class below it says what the elements mean: parse calls startElement and endElement for each
 * of them, in the order of the text. The data files of the game that are lists (worldinfo3, the preferences, the list of the
 * monkeys, ...) are read this way, each with a class of its own.
 *
 * The methods are the functions from 0x0036C1F8 to 0x0036C4DC; older sources call this class XmlParser.
 * The name XmlReader is not from the game.
 */
struct XmlReader {
    void *expat;    /* 0x04: XML_Parser, made by the constructor */

    XmlReader();
    virtual ~XmlReader();
    /* attributes: name, value, name, value, ..., 0 */
    virtual void startElement(const char *name, const char **attributes);
    virtual void endElement(const char *name);
    virtual void characterData(const char *text, s32 length);
    virtual void comment(const char *text);
    virtual void otherText(const char *text, s32 length);   /* what no other method gets (the default handler of expat) */

    /* Reads a text of `size` bytes, in pieces of 0x3000. isLast: nothing follows. 1 if all is well, otherwise 0. */
    s32 parse(const char *text, s32 size, s32 isLast);
};

#endif
