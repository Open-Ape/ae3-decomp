#include "common.h"
#include "game/enemies/ShieldRobot.h"

/* Sets the sequence cursor back to the first symbol of the text in the robot's settings, at startup and when the
 * encounter sequence begins. */
s32 ShieldRobot_onEncounteredSequence(ShieldRobot *self) {
    *(s32 *)&self->unknown_6B4 = (s32) ((s32)self->param + 0x1A0);
    return 0;
}
