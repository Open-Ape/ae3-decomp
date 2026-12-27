#ifndef GAME_SYSTEM_TUTORIAL_STAGES_H
#define GAME_SYSTEM_TUTORIAL_STAGES_H

#include "game/types.h"

extern "C" {
/* The number of the gadget that is tried out in the tutorial stage with this name ("tg_ami": 2, the net); 0 for any other stage. */
s32 AreaInfo_getTutorialGadget(const simd::Octaword *name);
/* The same for the costumes ("tb_kni": 1, the knight). */
s32 AreaInfo_getTutorialCostume(const simd::Octaword *name);
}

#endif
