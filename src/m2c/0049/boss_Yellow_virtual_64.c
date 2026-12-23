#include "common.h"

void *func_00107118(s32, void *, void *, s32, s32, s32);
void func_0010CD14(void *);

typedef struct {
    u8 pad0[0x58];
    s32 state;
    u8 pad5C[0x1594];
    u8 effect[0x180];
    u8 a[0x80];
    u8 b[0x10];
} boss_Yellow;

void boss_Yellow_virtual_64(boss_Yellow *self)
{
    if (self->state == 10) {
        func_0010CD14(func_00107118(0, self->a, self->b, 0, 0, 0));
    } else {
        func_0010CD14(self->effect);
    }
}
