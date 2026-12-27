#ifndef GAME_ENTITY_BOSS_MANAGER_H
#define GAME_ENTITY_BOSS_MANAGER_H

#include "game/entity.h"

/* The base class of the managers of the boss stages (boss::Manager): one manager for each boss, which creates the boss.
 * With the debug functions switched on, update calls a virtual function for each of four buttons of the pad. */
struct boss_Manager : Entity {
    void *tasks;            /* 0x58: owner of the list boss_attachments; update and preDraw call every item of it */

    boss_Manager(const simd::Octaword &name);

    virtual ~boss_Manager() throw();
    virtual void preDraw();
    virtual void update();
    virtual void onDebugPad200();   /* 0x2C: the number is the bit of the button */
    virtual void onDebugPad80();    /* 0x30 */
    virtual void onDebugPad100();   /* 0x34 */
    virtual void onDebugPad40();    /* 0x38 */
};

/* sizeof is 0x60, but a class below it begins with its own members at 0x5C: mostly the pointer to the boss. */

#endif
