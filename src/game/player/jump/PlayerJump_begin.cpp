/* Belongs to jump.cpp. Alone because of its build.flags: with -fno-cse-skip-blocks the numbers are loaded again behind the branch. */
#include "game/player/player.h"
#include "game/player/jump.h"

/* First step: begins to bend the knees. The ninja needs 3 frames less. */
PlayerState *PlayerJump::begin()
{
    f32 speed = 1.0f;
    PlayerBody *body = this->body;

    body->stateFlags = STATE_NO_FALL;
    PlayerFace_setMood(&body->face, 0);
    body->air = AIR_TAKE_OFF;
    body->action = ACTION_JUMP;
    const char *name = PlayerBody_getMotionName(body, "jp1_?", -1);
    MotionClip clip = playerMotion_make(name, MotionPart(speed, 2.0f));
    if (crouchPart == 0.0f) {
        playOnce(body, clip, 1, speed);
        step = &PlayerJump::takeOff;
        return PlayerState_updateAll(this);
    } else {
        s32 frames = 7;
        if (PlayerBody_hasInput(body, INPUT_MOVE)) {
            /* matching device: a jump stays here in place of a conditional move. */
            asm("");
            frames = 5;
        }
        /* matching device: one variable for COSTUME_NINJA and AIR_SECOND_JUMP keeps the number in a register. */
        s32 three = 3;
        if (player_getCostume() == three) {
            frames -= 3;
            speed = 2.0f;
        }
        if (crouchPart != 1.0f) {
            speed /= crouchPart + crouchPart;
            frames = (s32)((f32)frames * crouchPart);
        }
        crouchFrames = (s32)(((f32)(frames + 1) + 0.499999f) * game_pictureRate * 0.016666666f);
        playOnce(body, clip, 2, speed);
        if (air == three)
            step = &PlayerJump::jumpAgain;
        else
            step = &PlayerJump::crouch;
        return PlayerState_updateAll(this);
    }
}
