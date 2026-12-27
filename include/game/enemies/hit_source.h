#ifndef GAME_ENEMIES_HIT_SOURCE_H
#define GAME_ENEMIES_HIT_SOURCE_H

#include "game/types.h"

struct Entity;

extern "C" {
/* Whether a hit from this object counts for an enemy. Hits from other enemies, from monkeys and from the shots of monkeys do not.
 * source may be 0: that counts. */
s32 enemy_isHurtBy(Entity *source);
}

#endif
