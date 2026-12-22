#include "common.h"

namespace ComponentParameter {

/* Virtual slots inferred from the reader, the setter and the getter used below. */
struct Request {
    s128 name[2];
    char *text;
    s32 limit;
    struct Components *last;
    s32 count;
};

struct Channel {
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual s32 read(Request *request);
    virtual void set(f32 value);
    virtual f32 get();
    u8 pad[0x3C];
};

struct Components {
    u8 pad[0x40];
    Channel x, y, o, base;

    /* The accessors return pointers, so the calls stay virtual. */
    Channel *getX() { return &x; }
    Channel *getY() { return &y; }
    Channel *getO() { return &o; }
    Channel *getBase() { return &base; }

    void setAll(s32 v)
    {
        f32 value = v;
        getBase()->set(value);
        getX()->set(value);
        getY()->set(value);
        getO()->set(value);
    }
    void copy(Components *from)
    {
        if (this == from)
            return;
        getBase()->set(from->getBase()->get());
        getX()->set(from->getX()->get());
        getY()->set(from->getY()->get());
        getO()->set(from->getO()->get());
    }
};

extern "C" {
char *strchr(const char *, int);
char *strncpy(char *, const char *, u32);
s32 func_001659B8(const char *src, char *dst, const char *delims);

s32 func_00165C5C(Components *self, Request *request)
{
    char *end = strchr(request->text, ':');
    if (!end) {
        self->setAll(0);
    } else {
        request->count++;
        if (end == request->text) {
            request->text++;
            if (!request->last)
                self->setAll(0);
            else
                self->copy(request->last);
        } else {
            char text[0x80];
            s32 length = end - request->text;
            strncpy(text, request->text, length + 1);
            text[length] = 0;
            request->text += length + 1;
            Request part = *request;
            part.text = text;
            self->getBase()->read(&part);
            char *s = part.text;
            char c;
            while ((c = *s++) != 0) {
                if (c == '/') {
                    char word[0x80];
                    s += func_001659B8(s, word, "/:");
                    if (word[0] == 0)
                        break;
                    if (word[0] == 'y')
                        self->getY()->set(1.0f);
                    else if (word[0] == 'x')
                        self->getX()->set(1.0f);
                    else if (word[0] == 'o')
                        self->getO()->set(1.0f);
                }
            }
        }
    }
    request->last = self;
    return 1;
}
}

} // namespace ComponentParameter
