#include "common.h"
#include "game/enemies/PowerLoader.h"

struct Frame {
    u8 pad[0x40];
    s128 pos;
};

extern "C" s128 entity_getNearestTargetPoint(s32, s128);

/* Returns the nearest target point on the player relative to the loader's position. */
extern "C" s128 PowerLoader_getPlayerPoint(PowerLoader *self)
{
    Frame *frame = (Frame *)self->body;
    return entity_getNearestTargetPoint(self->unknown_6B0, frame->pos);
}
