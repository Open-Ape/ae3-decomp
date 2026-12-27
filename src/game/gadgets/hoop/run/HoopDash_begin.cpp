/*
 * How the run with the full hoop begins. The rest of HoopDash is in include/game/gadgets/hoop.h and src/game/gadgets/hoop.cpp.
 *
 * matching device: a file of its own, because HoopDash::beginRun needs --param max-pending-list-length=8 (build.flags) for the
 * order in which the name of the sound is stored. HoopDash::begin matches with and without it; it is here because its constants
 * give those of the other function their places.
 */

#define HOOP_CLASSES_ONLY
#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/gadgets/hoop.h"

/* Runs at once if the left stick is pushed, else waits. */
PlayerState *HoopDash::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_KEEPS_LANDING | STATE_HAS_HIT;
    player->action = ACTION_PERFORM;
    PlayerBody_closeGadgetSelect(player);
    angle = 0.0f;
    unknown_34 = 0;
    updatesToSerial = 8;
    serial = newSerial();
    bool runs = PlayerBody_getLeftLength(player) >= 0.9f;
    if (runs)
        phase = &HoopDash::beginRun;
    else
        phase = &HoopDash::beginWait;
    return PlayerState_updateAll(this);
}

static const Name32 SOUND = {"GmcHoopDash_LP"};

/* A phase of HoopDash: the player starts to run on the spot; the speed comes 15 frames later. */
PlayerState *HoopDash::beginRun()
{
    PlayerBody *player = this->body;
    PlainMotionClip motion;
    PlayerBody_startSlide(player, -156.0f);
    playerMotion_makeWhole(&motion, "run_s");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 5, 1.0f)->newest->tracks[0].once = 1;
    simd::Octaword sound;
    /* matching device: both halves are loaded before the first one is stored. */
    u128 lo = SOUND.name.lo;
    u128 hi = SOUND.name.hi;
    asm("" : "+r"(lo) : "r"(hi));
    sound.lo = lo;
    sound.hi = hi;
    updatesToSpeed = updatesOf(15.499998f);
    updatesToDust = updatesOf(30.499998f);
    hoop_startDashSound(&sound);
    phase = &HoopDash::run;
    return PlayerState_updateAll(this);
}
