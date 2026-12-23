#include "common.h"

void func_00332428(void *, s32);
s32 func_00351218(void *);

typedef struct {
    u8 pad0[0x2E8];
    u8 sub[0x1A4];
    s32 flags;
    u8 pad490[0x3B0];
    s32 mode;
    u8 pad844[8];
    s32 sub_mode;
    u8 pad850[0xC1];
    u8 busy;
} Body;

typedef struct { s32 a, b; } Pair;

typedef struct {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[8];
    Pair anim;
    u8 pad34[4];
    f32 speed;
} Actor;

typedef struct {
    u8 pad[0x70];
    f32 speed;
} Params;

extern Params *D_00697CF4;
extern Pair D_0070E6A0;

s32 func_00599B74(Actor *self)
{
    Body *b = self->body;
    b->mode = 0x24;
    b->sub_mode = 0xD;
    b->flags |= 0x20;
    b->busy = 1;
    func_00332428(b->sub, 0);
    {
        Pair *src = &D_0070E6A0;
        f32 speed = D_00697CF4->speed;
        s32 x = src->a;
        s32 y = src->b;
        self->speed = speed;
        self->anim.a = x;
        self->anim.b = y;
    }
    return func_00351218(self);
}
