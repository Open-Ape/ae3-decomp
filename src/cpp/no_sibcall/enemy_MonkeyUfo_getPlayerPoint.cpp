#include "common.h"

struct Frame {
    u8 pad[0x40];
    s128 pos;
};

extern "C" s128 entity_getNearestTargetPoint(s32, s128);

/* Returns the player target point nearest the UFO puppet. */
extern "C" s128 enemy_MonkeyUfo_getPlayerPoint(u8 *self)
{
    Frame *frame = *(Frame **)(self + 0x24);
    return entity_getNearestTargetPoint(*(s32 *)(self + 0x6BC), frame->pos);
}
