#include "common.h"

u128 func_0034526C(void *);
s32 func_00343800(void *);
s32 func_00351218(void *);

typedef struct {
    u8 pad0[0x7C8];
    s32 f7C8;
} Body;

typedef struct {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0xC];
    s32 anim[2];
    u8 pad38[0x28];
    u128 pos;
} Actor;

extern s32 D_0070AB48[2];
extern s32 D_0070AB50[2];

s32 func_00586CF8(Actor *self)
{
    Body *b = self->body;
    s32 x, y;
    u128 pos = func_0034526C(b);
    Body *b2 = self->body;
    self->pos = pos;
    b->f7C8 = 0;
    if (func_00343800(b2)) {
        x = D_0070AB48[0];
        y = D_0070AB48[1];
    } else {
        x = D_0070AB50[0];
        y = D_0070AB50[1];
    }
    self->anim[0] = x;
    self->anim[1] = y;
    return func_00351218(self);
}
