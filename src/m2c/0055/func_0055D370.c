#include "common.h"

typedef struct {
    u128 q[5];
} Block;

typedef struct {
    u8 pad[0x40];
    _Bool set;
    u8 pad41[0xF];
    Block block;
} Object;

s32 func_0055D370(Object *self, s32 unused, Block *src)
{
    self->set = 1;
    self->block = *src;
    return 1;
}
