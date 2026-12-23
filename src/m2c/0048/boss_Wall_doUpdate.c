#include "common.h"

void func_0048FA4C(void *);
void func_0048FBE4(void *);

typedef struct {
    u8 pad[0x58];
    s32 state;
} boss_Wall;

void boss_Wall_doUpdate(boss_Wall *self)
{
    switch (self->state) {
    case 0:
        break;
    case 1:
        return;
    case 2:
        func_0048FA4C(self);
        break;
    case 3:
        func_0048FBE4(self);
        break;
    }
}
