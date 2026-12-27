#include "common.h"
#include "game/enemies/enemy_MonkeyRobot.h"

struct Frame {
    u8 pad[0x40];
    s128 pos;
};

extern "C" s128 entity_getNearestTargetPoint(s32, s128);

/* Finds the player target point nearest the robot puppet for aiming and movement. */
extern "C" s128 enemy_MonkeyRobot_getPlayerPoint(enemy_MonkeyRobot *self)
{
    Frame *frame = (Frame *)self->model;
    return entity_getNearestTargetPoint(self->unknown_77C, frame->pos);
}
