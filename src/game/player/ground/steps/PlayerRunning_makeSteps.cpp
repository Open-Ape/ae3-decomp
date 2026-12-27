/* Belongs to ground.cpp. Alone because of its build.flags: -fno-strict-aliasing keeps the order in which a part is copied. */
#include "game/player/player.h"
#include "game/player/ground.h"

extern "C" {
extern f32 D_00697000;      /* seconds of a motion in one update */
}

#ifdef VERSION_SCPS_15096
static inline f32 wholeFrame(f32 frame)
{
    f32 whole;
    /* matching device: the fraction is cut off inside of the floating-point unit. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(whole) : "f"(frame));
    return whole;
}
#endif

/* The feet: which one is in front (for the next swing, only in normal clothes), and the sound when one comes down. */
void PlayerRunning::makeSteps(PlayerBody *body)
{
    s32 motion;
    s32 action = body->action;
    if (action != ACTION_START_RUN)
        motion = action == ACTION_RUN ? STEPS_RUN : STEPS_SNEAK;
    else
        motion = STEPS_START;
    const StepTable *table = &D_00710190[player_getCharacter()][motion];
    s32 i = 0;
    s32 count = table->count;
    if (count > 0) {
        do {
            StepPart part;
            const u8 *row = (const u8 *)(i * sizeof(StepPart) + (u32)table);    /* its part begins 4 bytes further */
            ++i;
            /* matching device: the part is copied word by word, the last one through this register. */
            *(s32 *)&part.until = *(const s32 *)(row + 8);
            f32 until = part.until;
            part.foot = *(const s32 *)(row + 4);
            register f32 last asm("t5") = *(const f32 *)(row + 12);
            part.sound = last;
            if (until < 0.0f)
                until = PlayerBody_getMotionLength(body);
            f32 frame = PlayerBody_getMotionFrame(body);
            if (frame <= until) {
                if (player_getCostume() == COSTUME_NORMAL)
                    body->stepPhase = part.foot;
                else
                    body->stepPhase = 0;
                f32 sound = part.sound;
#ifdef VERSION_SCPS_15096
                if (sound >= 0.0f && wholeFrame(frame) + 1.0f == sound && lastStepFrame != sound) {
#else
                if (sound >= 0.0f && sound <= frame && frame < sound + D_00697000 * 60.0f && lastStepFrame != sound) {
#endif
                    /* matching device: the frame stays in its register. */
                    asm("" : "+f"(sound));
                    lastStepFrame = sound;
                    PlayerEffects_makeStep(&body->effects, gaitOf(this->body) == GAIT_SNEAK);
                }
                break;
            }
        } while (i < count);
    }
}
