#ifndef GAME_MODELS_ANIMATOR_POSTURES_H
#define GAME_MODELS_ANIMATOR_POSTURES_H

#include "game/models/animator.h"

/*
 * What the three functions that sample motions share: AnimBlender::getMotion (two of them) and Animator::getPosture.
 * The sampled postures are only needed inside one function, so they go to the scratchpad if they fit there.
 */

enum {
    SCRATCH_POSTURES = 256      /* up to so many sampled postures (12 KB) are kept in the scratchpad (16 KB) */
};

extern "C" {
/* Take and give back one of the four pages of 4 KB of the scratchpad, the fast memory in the processor. */
void *scratchpad_take(s32 page) throw();
void scratchpad_giveBack(s32 page) throw();

void Animator_initialize(Animator *self) throw();
void AnimLayer_mix(AnimLayer *self, I3mPosture_s *out, I3mPosture_s *sampled, s32 parts, f32 time, f32 keep) throw();
}

/* Space for sampled postures: the whole scratchpad if they fit there. */
static inline I3mPosture_s *takePostures(bool small, s32 count, const char *function)
{
    I3mPosture_s *postures;
    if (small) {
        postures = (I3mPosture_s *)scratchpad_take(0);
        scratchpad_take(1);
        scratchpad_take(2);
        scratchpad_take(3);
    } else {
        postures = (I3mPosture_s *)MemoryManager_allocate(count * sizeof(I3mPosture_s), "", function);
    }
    return postures;
}

static inline void givePostures(bool small, I3mPosture_s *postures)
{
    if (small) {
        scratchpad_giveBack(0);
        scratchpad_giveBack(1);
        scratchpad_giveBack(2);
        scratchpad_giveBack(3);
    } else {
        MemoryManager_free(postures);
    }
}

#endif
