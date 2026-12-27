#ifndef GAME_GAME_TRIAL_H
#define GAME_GAME_TRIAL_H

/*
 * The time attack ("trial" in the files of the game): the best time of each stage, the medal for a time, and what happens when such a
 * stage is over. All times are in hundredths of a second.
 */

#include "game/types.h"

#ifdef __cplusplus

/* What happens between the end of a stage and what comes next (StageStarting_begin chooses one of three). The name is ours. */
struct StageClearAct {
    virtual ~StageClearAct() {}     /* 0x00, 0x04 */
    virtual void begin() = 0;       /* 0x08 */
    virtual s32 update() = 0;       /* 0x0C: one frame; 0 when it is over */
};

extern "C" {
/* The best time so far, 0 for none. It is the value "trial_<stage>" of getGameValues, and so it goes into the save. */
s32 timeAttack_getBestTime(const simd::Octaword *stage);
void timeAttack_setBestTime(const simd::Octaword *stage, s32 time);
/* TimeAttackMedal (stage_start.h): which medal the time is good for. */
s32 timeAttack_getMedal(const simd::Octaword *stage, s32 time);
/* The player stands still for 3 seconds. */
StageClearAct *createTimeAttackEnd();
}

#endif

#endif
