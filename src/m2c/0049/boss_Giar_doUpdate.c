#include "common.h"

void func_00497324(void *);

typedef struct {
    u8 pad[0x58];
    s32 state;
} boss_Giar;

void boss_Giar_doUpdate(boss_Giar *self)
{
    switch (self->state) {
    case 0:
        break;
    case 1:
        return;
    case 2:
        func_00497324(self);
        break;
    }
}
