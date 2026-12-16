#include "common.h"

struct Node { u8 pad[0x4C]; s32 kind; };
struct Holder { u8 pad[4]; Node *node; };
struct Listener;
struct ListenerVt { void (*notify)(Listener *, void *); };
struct Listener { ListenerVt *vt; };
struct Self {
    void *owner;
    u8 pad4[8];
    bool active;
    u8 padD[0x90 - 0xD];
    Holder *holder;
    bool done;
    u8 pad95[3];
    f32 f98;
    f32 f9C;
    u8 timer[4];
    f32 fA4;
    u8 padA8[0xC4 - 0xA8];
    Listener *listener;
};

extern "C" {
void func_0020CCB0(Node *);
void func_0023964C(void *);
}

extern "C" void func_0017D92C(Self *self)
{
    if (self->owner == 0)
        return;
    if (!self->active)
        return;
    /* matching device: keep self live here. */
    __asm__ volatile("" : : "r"(self));
    Holder *h = self->holder;
    Node *n;
    if (h != 0 && (n = h->node) != 0) {
        func_0020CCB0(n);
        if (n->kind != 4)
            return;
        if (self->done)
            return;
        if (self->listener)
            self->listener->vt->notify(self->listener, self);
        self->active = 0;
        self->done = 1;
    } else {
        func_0023964C(self->timer);
        f32 &out = self->f98;
        f32 v;
        if (self->f9C < 0.0f)
            v = -self->fA4;
        else
            v = self->fA4;
        out = v;
    }
}
