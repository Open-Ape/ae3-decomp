#include "common.h"

/* A text callback copies its key and limits the payload to 255 characters. */
struct Key { s128 a, b; };
struct Event {
    Key key;
    char *text;
    s32 id;
    void *arg0, *arg1;
};
struct Context {
    u8 pad[0x20];
    u8 table[0xD0];
    s32 id;
};
struct Listener {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual s32 text(const Key *, Event *);
};
struct Reader {
    u8 pad[8];
    Context *context;
    Listener *listener;
    Key key;
    u8 pad30[4];
    u8 direct, special;
};

extern "C" {
char *strncpy(char *, const char *, u32);
s32 func_00166380(void *, const Key *, Event *);
s32 func_0015F7D0(Context *, const Key *, Event *);
}

extern "C" void func_00160310(Reader *self, const char *src, s32 length)
{
    bool found = false;
    for (s32 i = 0; i < length; ++i) {
        char c = src[i];
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r') {
            found = true;
            break;
        }
    }
    if (!found)
        return;

    struct { char text[256]; Event event; } tmp;
    if (length > 255)
        length = 255;
    strncpy(tmp.text, src, length);
    Event *event = &tmp.event;
    tmp.text[length] = 0;
    s128 ka = self->key.a;
    s128 kb = self->key.b;
    event->key.b = kb;
    event->key.a = ka;
    event->id = self->context->id;
    event->text = tmp.text;
    event->arg0 = 0;
    event->arg1 = 0;
    const Key *key = &self->key;
    if (self->special)
        func_00166380(self->context->table, key, event);
    else if (self->direct || !self->listener)
        func_0015F7D0(self->context, key, event);
    else
        self->listener->text(key, event);
}
