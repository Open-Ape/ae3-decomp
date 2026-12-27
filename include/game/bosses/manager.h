#ifndef GAME_BOSSES_MANAGER_H
#define GAME_BOSSES_MANAGER_H

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/entity.h"

/*
 * The base class of the managers of the boss stages (boss::Manager). Each boss has a manager of its own, which creates
 * the boss, its weapons and the enemies of the stage, and loads what the fight needs. It lives as long as the stage.
 *
 * With the debug functions switched on, update calls a virtual function for each of the four buttons on the right.
 */
struct boss_Manager : Entity {
    void *effects;          /* 0x58: owner of the list boss_attachments; update and preDraw call every item of it */

    boss_Manager(const simd::Octaword &name);

    virtual ~boss_Manager() throw();
    virtual void preDraw();
    virtual void update();
    virtual void onDebugCircle();   /* 0x2C */
    virtual void onDebugCross();    /* 0x30 */
    virtual void onDebugSquare();   /* 0x34 */
    virtual void onDebugTriangle(); /* 0x38 */
};

/* sizeof is 0x60, but a class below it begins with its own members at 0x5C: mostly the pointer to the boss. */

/*
 * Creates the manager of a boss in its first update and removes itself. The script of the stage creates it with the name of
 * the boss; the manager itself is made one step later, when the other objects of the stage are there.
 */
struct boss_ManagerCreator : Entity {
    u8 pad58[0x60 - 0x58];
    simd::Octaword boss;    /* 0x60: "white", "red", "pink", "blue", "yellow", "specter", "goliac", "goliac2", "tomouki" */

    boss_ManagerCreator(simd::Octaword boss);
    virtual ~boss_ManagerCreator() throw() {}
    virtual void update();
};

/* sizeof is 0x80. */

extern "C" {
void boss_Manager_construct_base(boss_Manager *self, const simd::Octaword *name);
void boss_Manager_destruct_base(boss_Manager *self);
/* Creates the manager of the boss with this name; 0 for an unknown name. */
boss_Manager *boss_createManager(const simd::Octaword &boss);

/* A boss answers query("monkey") with a part of itself, as an ordinary monkey does. Between the first two calls it answers 0:
 * enemy_isHurtBy uses them to tell bosses from monkeys. */
void boss_hideMonkeyPart();
void boss_showMonkeyPart();
u8 boss_isMonkeyPartHidden();
}

#endif
