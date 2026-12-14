#include "common.h"

typedef struct {
    u8 pad[0x60];
    s32 f60;
    s32 f64;
    s32 f68;
    _Bool f6C;
} Object;

void func_004B4E64(Object *self)
{
    s32 i = 3;
    while (i--) {
    }
    self->f60 = 0;
    self->f68 = 0;
    self->f6C = 0;
}
