#include "common.h"

void func_0048DB98(void *);
void func_0048DD94(void *);
void func_0010B020(void *);

typedef struct {
    u8 pad[0x58];
    s32 state;
    u8 pad5C[0x5A4];
    u8 anim[1];
} boss_White;

void boss_White_doUpdate(boss_White *self)
{
    switch (self->state) {
    case 1:
        func_0048DB98(self);
        break;
    case 2:
        func_0048DD94(self);
        break;
    }
    func_0010B020(self->anim);
}
