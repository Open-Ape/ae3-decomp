#include "common.h"
#include "game/enemies/SkyGeneratorPathSource.h"

typedef struct {
    u8 pad[0x9A0];
    u128 pos[2];
} Actor;

/* Saves the two path indices and endpoint rotations before a trial step, returning zero if a snapshot already exists. */
s32 SkyGeneratorPathSource_save(SkyGeneratorPathSource *self) {
    if (self->valid)
        return 0;
    self->valid = 1;
    ((u128 *)&self->saved)[0] = ((Actor *)self->owner)->pos[0];
    self->savedA = self->index;
    self->savedB = self->next;
    ((u128 *)&self->saved)[1] = ((Actor *)self->owner)->pos[1];
    return 1;
}
