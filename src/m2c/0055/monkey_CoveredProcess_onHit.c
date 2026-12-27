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

/* Remembers a hit on the cover, so that the next update shows it, and answers that the hit was taken. */
s32 monkey_CoveredProcess_onHit(Object *self, s32 unused, Block *src)
{
    self->set = 1;
    self->block = *src;
    return 1;
}
