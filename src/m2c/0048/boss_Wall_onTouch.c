#include "common.h"

s32 isPlayer(void *);

typedef struct {
    u8 pad[0x4C];
    u32 mode;
    u8 pad50[0x128 - 0x50];
    u8 found;
} boss_Wall;

static inline u8 IsIdle(boss_Wall *self)
{
    return self->mode < 2;
}

void boss_Wall_onTouch(boss_Wall *self, void *item)
{
    if (IsIdle(self)) {
        if (isPlayer(item)) {
            self->found = 1;
        }
    }
}

