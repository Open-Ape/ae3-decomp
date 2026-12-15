#include "common.h"

struct Handler;
typedef s32 (*HandleFn)(Handler *, void *, s32, void *, void *);
struct HandlerVt { u8 pad[0x24]; HandleFn handle; };
struct Handler { HandlerVt *vt; s32 state; };

struct Self { void *pad0; Handler *cur; };

extern "C" Handler *func_001DA1D4(Self *self) throw();

extern "C" u8 func_001DB240(Self *self, void *a, s32 flags, void *b, void *c)
{
    if ((flags & 0x60000000) && (u8)((flags >> 30) & 1)) {
        Handler *h = self->cur;
        s32 r = h->vt->handle(h, a, flags & 0x9FFFFFFF, b, c);
        if (r) {
            h->state = 8;
        }
        return (u8)r;
    }
    Handler *h = func_001DA1D4(self);
    s32 r = h->vt->handle(h, a, flags, b, c);
    if (r) {
        h->state = 8;
    }
    return (u8)r;
}
