#include "common.h"

extern f32 D_00635488;

typedef struct {
    s32 f0;
} Handle;

Handle *func_0025F0CC(void);
void func_0025F3DC(Handle *, s32, s32, f32, f32);

typedef struct {
    u8 pad[0xF4];
    f32 fF4;
    f32 fF8;
    s32 fFC;
    f32 f100;
} Object;

void func_002771C4(Object *self, s32 arg)
{
    if (self->fFC >= 0) {
        Handle h;
        f32 rate = D_00635488 * (self->fF8 * self->fF4);
        h.f0 = func_0025F0CC()->f0;
        func_0025F3DC(&h, self->fFC, arg, self->f100, rate);
    }
}
