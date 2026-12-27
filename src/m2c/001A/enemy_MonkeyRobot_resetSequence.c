#include "common.h"
#include "game/enemies/enemy_MonkeyRobot.h"

/* Points the robot's cursor back at the start of the action sequence string in its settings; called at startup. */
s32 enemy_MonkeyRobot_resetSequence(enemy_MonkeyRobot *self) {
    self->unknown_7A4 = (s32) ((s32)self->settings + 0x1A0);
    return 0;
}
