#ifndef GAME_MODELS_DISTANCE_SCALE_H
#define GAME_MODELS_DISTANCE_SCALE_H

/*
 * Monkeys are drawn a little larger when they are far away, so that one still finds them, and shrink to nothing where
 * they leave the view. Distances are measured from the camera along its line of sight.
 *
 *   distance          0 ... 150      ... 350       ... 500     ... 800     and more
 *   size of a monkey  1     grows to 1.2    stays 1.2     shrinks to 0     0
 *
 * The sizes that monkeys and small enemies have in general are here as well. A debug menu changes all of these numbers.
 */

#include "game/types.h"

extern "C" {
/* The factor for an object at this distance, 0 to distanceScale_factor. */
f32 distanceScale_at(f32 distance);
/* The same for a position in the world, seen from the present camera. */
f32 distanceScale_atPosition(u128 position);
/* From this distance on nothing is drawn: distanceScale_shrinkEnd. */
f32 distanceScale_getEnd();

f32 getMonkeyScale();       /* 1.1: the size of all monkeys */
f32 getEnemyScale();        /* 1.36: the size of the small enemies ("zako") */

void distanceScale_openDebugMenu();
s32 distanceScale_isDebugMenuOpen();
}

#endif
