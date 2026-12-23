#ifndef GAME_ENTITY_BOSS_DEMOPROXY_H
#define GAME_ENTITY_BOSS_DEMOPROXY_H

#include "game/entity.h"

/* Removes the enemies and the bosses, plays the demo of the boss and removes itself when it is over (boss::DemoProxy). */
struct boss_DemoProxy : Entity {
    u8 pad58[0x60 - 0x58];
    u8 camera[0x60];        /* 0x60: constructed by func_00105300 */
    void *demo;             /* 0xC0: found by its name with func_0022D188 */

    boss_DemoProxy();
    virtual ~boss_DemoProxy() throw();
    virtual void update();
};

/* sizeof is 0xD0. */

#endif
