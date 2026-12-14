#include "common.h"

typedef struct {
    u8 pad[0x20];
    s32 f20;
    s32 f24;
    _Bool f28;
    s32 f2C;
} Object;

void func_004B7BE8(Object *self)
{
    s32 i = 1;
    while (i--) {
    }
    self->f20 = 0;
    self->f24 = 0;
    self->f28 = 0;
    self->f2C = 0;
}
