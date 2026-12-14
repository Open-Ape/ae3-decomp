#include "common.h"

typedef struct {
    u8 pad[0x9A0];
    u128 pos[2];
} Actor;

typedef struct {
    u8 pad[4];
    Actor *actor;
    s32 a;
    s32 b;
    _Bool saved;
    s32 sa;
    s32 sb;
    u8 pad1C[4];
    u128 pos[2];
} Obj;

s32 func_00197070(Obj *self) {
    if (self->saved)
        return 0;
    self->saved = 1;
    self->pos[0] = self->actor->pos[0];
    self->sa = self->a;
    self->sb = self->b;
    self->pos[1] = self->actor->pos[1];
    return 1;
}
