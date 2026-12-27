#ifndef GAME_SYSTEM_XML_READER_H
#define GAME_SYSTEM_XML_READER_H

#include "common.h"

/*
 * Reads an XML file with the library expat 1.95.8: the base class of everything that takes settings from such a file. A class below it
 * is told about each part of the file, in the order of the file. (The functions of this class are in the area sound.)
 */
struct XmlReader {
    virtual ~XmlReader();                                                   /* +00, +04 */
    /* <name attribute="value">; attributes: names and values in turn, 0 at the end. */
    virtual void onElementBegin(const char *name, const char **attributes); /* +08 */
    virtual void onElementEnd(const char *name);                            /* +0C */
    /* Text between two elements; it can come in several pieces, without a 0 at the end. */
    virtual void onText(const char *text, s32 length);                      /* +10 */
    virtual void onComment(const char *text);                               /* +14 */
    virtual void onProcessingInstruction(const char *target, const char *data);     /* +18 */

    void *parser;               /* 0x4: XML_Parser of expat */

    XmlReader();
};

/* sizeof is 8. */

extern "C" {
/* Reads the next piece of a file; isLast: there is no more. Returns 1 if it was right. */
s32 XmlReader_parse(XmlReader *self, const char *text, s32 length, s32 isLast);
}

#endif
