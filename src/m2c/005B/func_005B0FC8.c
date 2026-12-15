#include "common.h"

void func_0034AC78(void *, s32);
void func_0034D9D4(void *);
void func_00202DE8(f32, f32);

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

void func_005B0FC8(Actor *self)
{
    Body *b = self->body;
    s32 on = self->f180 != 0;
    List *l;
    b->flags |= 0x100;
    l = b->list;
    func_0034AC78(l->items[l->index], on);
    func_0034D9D4(self);
    func_00202DE8(0.0f, 2.0f);
}
