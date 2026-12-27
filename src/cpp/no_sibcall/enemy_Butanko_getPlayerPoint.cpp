#include "common.h"
#include "game/enemies/enemy_Butanko.h"

struct Frame {
    u8 pad[0x40];
    s128 pos;
};

extern "C" s128 entity_getNearestTargetPoint(s32, s128);

/* Finds the player's target point nearest to Butanko's current position. */
extern "C" s128 enemy_Butanko_getPlayerPoint(enemy_Butanko *self)
{
    Frame *frame = (Frame *)self->body;
    return entity_getNearestTargetPoint(self->unknown_774, frame->pos);
}
