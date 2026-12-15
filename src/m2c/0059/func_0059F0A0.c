#include "common.h"

void func_0034FD30(void *, void *);

typedef struct {
    u8 pad0[0x208];
    f32 f208;
    f32 f20C;
    f32 f210;
    f32 f214;
    f32 f218;
    s32 flags;
} Cam;

typedef struct {
    u8 pad0[0x64];
    f32 f64;
} Actor;

void func_0059F0A0(Actor *self, Cam *c)
{
    f32 v = 0.3f;
    c->f208 = v;
    c->f20C = v;
    c->f214 = v;
    c->f218 = 0.05f;
    c->flags &= ~0x40;
    c->f210 = self->f64;
    func_0034FD30(self, c);
}
