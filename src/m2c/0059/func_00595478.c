#include "common.h"

void func_00325A74(void *);
void _ZdlPv(void *);

extern u8 D_006B29E8[];

typedef struct {
    u8 pad[0x144];
    f32 f144, f148;
    u8 pad14C[8];
    f32 f154, f158, f15C;
} Body;

typedef struct {
    u8 pad[0x46];
    u8 f46;
} Shadow;

typedef struct {
    void *vtable;
    u8 pad[0x1C];
    Body *body;
    u8 pad24[0x144];
    Shadow *shadow;
} Object;

void func_00595478(Object *self)
{
    f32 zero = 0.0f;
    Body *b = self->body;
    Shadow *s = self->shadow;
    self->vtable = D_006B29E8;
    b->f144 = zero;
    s->f46 = 0;
    b->f15C = zero;
    b->f158 = zero;
    b->f148 = zero;
    b->f154 = zero;

    func_00325A74(self);
    _ZdlPv(self);
}
