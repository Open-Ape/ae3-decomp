#ifndef GAME_ENTITY_BOSS_BOSSBASE_006A43B8_H
#define GAME_ENTITY_BOSS_BOSSBASE_006A43B8_H

#include "game/entity.h"

/* Creates the manager of a boss in its first update (func_001116B8) and removes itself. */
struct boss_bossBase_006A43B8 : Entity {
    u8 pad58[0x60 - 0x58];
    simd::Octaword boss;    /* 0x60: the name of the boss */

    boss_bossBase_006A43B8(const simd::Octaword &boss);
    virtual ~boss_bossBase_006A43B8() throw();
    virtual void update();
};

#endif
