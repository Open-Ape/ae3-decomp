#include "common.h"

typedef struct XmlReader {
    void *vtbl;
    void *parser;
} XmlReader;

extern u8 D_006B40C8[];
extern void *XML_ParserCreate(const char *encoding);
extern void XML_SetUserData(void *parser, void *data);
extern void XML_SetElementHandler(void *parser, void *start, void *end);
extern void XML_SetCharacterDataHandler(void *parser, void *h);
extern void func_003D6DE8(void *parser, void *h);
extern void XML_SetCommentHandler(void *parser, void *h);
extern void func_0036C470(void **, const char *);
extern void func_0036C44C(void **, const char *, const char **);
extern void func_0036C494(void **, const char *, s32);
extern void func_0036C4DC(void **);
extern void func_0036C4B8(void **);




void func_0036C280(XmlReader *self) {
    self->vtbl = D_006B40C8;
    self->parser = XML_ParserCreate(0);
    XML_SetUserData(self->parser, self);
    XML_SetElementHandler(self->parser, func_0036C44C, func_0036C470);
    XML_SetCharacterDataHandler(self->parser, func_0036C494);
    func_003D6DE8(self->parser, func_0036C4DC);
    XML_SetCommentHandler(self->parser, func_0036C4B8);
}
