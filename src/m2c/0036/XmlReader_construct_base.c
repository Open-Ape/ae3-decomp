#include "common.h"

typedef struct XmlReader {
    void *vtbl;
    void *parser;
} XmlReader;

extern u8 XmlReader_vtable[];
extern void *XML_ParserCreate(const char *encoding);
extern void XML_SetUserData(void *parser, void *data);
extern void XML_SetElementHandler(void *parser, void *start, void *end);
extern void XML_SetCharacterDataHandler(void *parser, void *h);
extern void XML_SetDefaultHandler(void *parser, void *h);
extern void XML_SetCommentHandler(void *parser, void *h);
extern void XmlReader_callEndElement(void **, const char *);
extern void XmlReader_callStartElement(void **, const char *, const char **);
extern void XmlReader_callCharacterData(void **, const char *, s32);
extern void XmlReader_callDefault(void **);
extern void XmlReader_callComment(void **);

void XmlReader_construct_base(XmlReader *self) {
    self->vtbl = XmlReader_vtable;
    self->parser = XML_ParserCreate(0);
    XML_SetUserData(self->parser, self);
    XML_SetElementHandler(self->parser, XmlReader_callStartElement, XmlReader_callEndElement);
    XML_SetCharacterDataHandler(self->parser, XmlReader_callCharacterData);
    XML_SetDefaultHandler(self->parser, XmlReader_callDefault);
    XML_SetCommentHandler(self->parser, XmlReader_callComment);
}
