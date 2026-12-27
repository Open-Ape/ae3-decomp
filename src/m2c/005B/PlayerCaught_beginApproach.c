#include "common.h"

void CatchTarget_strike(void *, s32);
void CatchAction_prepareSuccess(void *);
void music_fadeTo(f32, f32);

typedef struct {
    u8 pad0[4];
    void **items;
    u8 pad8[0x14];
    s32 index;
} List;

typedef struct {
    u8 pad0[0x40C];
    List *list;
    u8 pad410[0x7C];
    s32 flags;
} Body;

typedef struct {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x15C];
    s32 f180;
} Actor;

/* Prepares the scene in which the player is caught and fades the music to silence over two seconds. */
void PlayerCaught_beginApproach(Actor *self)
{
    Body *b = self->body;
    s32 on = self->f180 != 0;
    List *l;
    b->flags |= 0x100;
    l = b->list;
    CatchTarget_strike(l->items[l->index], on);
    CatchAction_prepareSuccess(self);
    music_fadeTo(0.0f, 2.0f);
}
