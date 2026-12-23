#include "common.h"

void func_0048164C(void *);
void func_0048180C(void *);

typedef struct {
    u8 pad[0x58];
    s32 state;
} boss_Missile_006A5180;

void boss_Missile_006A5180_doUpdate(boss_Missile_006A5180 *self)
{
    switch (self->state) {
    case 0:
        break;
    case 1:
        return;
    case 2:
        func_0048164C(self);
        break;
    case 3:
        func_0048180C(self);
        break;
    }
}
