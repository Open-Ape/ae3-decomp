#include "common.h"

/* The copy stride and allocation sizes suggest a name and an owned buffer. */
struct Name { s128 lo, hi; };
struct Buffer { u8 *bytes; s32 size; };
struct Request {
    void *vt;
    s32 state, index, id, result;
    Name name;
    Buffer *buffer;
};
struct Stream { void *data; };

extern "C" {
void *func_00252E1C(void);
s32 func_00252CF0(void *, u8);
void *func_00252CD8(void *, s32, s32);
void func_0026E704(Stream *, void *);
void func_0026EA64(Stream *);
s32 *func_0028A31C(void);
const char *func_0026E8BC(Stream *, s32);
void Octaword_fromText(Name *, const char *);
void func_0025CC5C(Buffer *, const Name *);
s32 func_0028A53C(s32 *, const void *);
void func_0026E7D8(Stream *);

void func_00532F50(Request *self, bool reset)
{
    char text[32];
    Name name;
    Stream stream;
    void *manager = func_00252E1C();
    switch (self->state) {
    case 0:
        break;
    case 1:
        if (reset)
            func_00252CF0(manager, 1);
        if (func_00252CD8(manager, self->index, self->id)) {
            Stream *s = &stream;
            func_0026E704(s, func_00252CD8(manager, self->index, self->id));
            func_0026EA64(s);
            s32 *table = func_0028A31C();
            const char *src = func_0026E8BC(s, 0) + 5;
            char *dst = text;
            while (*src != '.' && *src)
                *dst++ = *src++;
            *dst = 0;
            Octaword_fromText(&name, text);
            self->name = name;
            Buffer *old = self->buffer;
            if (old) {
                if (old->bytes)
                    delete[] old->bytes;
                delete old;
            }
            Buffer *buffer = new Buffer;
            func_0025CC5C(buffer, &self->name);
            self->buffer = buffer;
            self->result = func_0028A53C(table, func_0026E8BC(s, 0));
            self->state = 0;
            func_0026E7D8(s);
        }
        break;
    }
}
}
