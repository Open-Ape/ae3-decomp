#include "common.h"

struct Name { u128 a, b; };
struct Item { s32 handle; s32 pad[3]; };
/* matching device: volatile preserves the order of the buffer loads */
struct Buffer { volatile s32 a, b; };
struct State {
    u8 pad[16];
    s32 handle;
    u8 pad14[24];
    Buffer *buffer;
    u8 *data;
    u8 *first, *second;
    u8 pad3C[12];
    Item items[6];
};
extern "C" {
extern Name D_006F1E90;
extern u8 D_00649910[];
void func_0036EDE8(s32);
void func_0036CC44(s32, s32, u8 *, s32);
s32 func_00270144(void *, u8 *);
void *func_002716BC();
void func_00371388(void *);
void func_003713E0(void *, u8 *);
void func_00371424(void *, const Name &, s32);
void func_0036C74C(Buffer *);
}

extern "C" void func_0052F9DC(State *s)
{
    if (s->handle) {
        for (s32 i = 0; i < 6; i++)
            func_0036EDE8(s->items[i].handle);
        if (!*s->first) {
            func_0036CC44(s->buffer->a, s->buffer->b, s->data, 0x10000);
            s32 offset = func_00270144(D_00649910, s->data);
            func_00371388(func_002716BC());
            func_003713E0(func_002716BC(), s->data + offset);
        }
        if (*s->first || *s->second) {
            void *p = func_002716BC();
            Name n = D_006F1E90;
            func_00371424(p, n, 0);
        }
        func_0036EDE8((s32)s->data);
        Buffer *buf = s->buffer;
        if (buf) {
            func_0036C74C(buf);
            ::operator delete(buf);
        }
        func_0036EDE8(s->handle);
        s->handle = 0;
    }
}
