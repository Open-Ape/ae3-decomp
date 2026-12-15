#include "common.h"

struct Handler;
typedef s32 (*HandleFn)(Handler *, void *, s32, void *, void *, u8);
struct HandlerVt { u8 pad[0x28]; HandleFn handle; };
struct Handler { HandlerVt *vt; s32 state; };

struct Self { void *pad0; Handler *cur; };

extern "C" Handler *func_001DA1D4(Self *self) throw();
extern "C" void func_00435D60(s32 mode) throw();

extern "C" u8 func_001DB31C(Self *self, void *a, s32 flags, void *b, void *c, u8 d)
{
    func_00435D60(0);
    if ((flags & 0x60000000) && (u8)((flags >> 30) & 1)) {
        Handler *h = self->cur;
        s32 r = h->vt->handle(h, a, flags & 0x9FFFFFFF, b, c, d);
        if (r) {
            h->state = 9;
        }
        return (u8)r;
    }
    Handler *h = func_001DA1D4(self);
    s32 r = h->vt->handle(h, a, flags, b, c, d);
    if (r) {
        h->state = 9;
    }
    return (u8)r;
}
