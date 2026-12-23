#ifndef GAME_ENTITY_BOSS_CUTIN_H
#define GAME_ENTITY_BOSS_CUTIN_H

#include "game/entity.h"

/* A short scene that breaks into the fight (boss::Cutin). All other objects stand still while it plays. */
struct boss_Cutin : Entity {
    const void *cameraTable;    /* 0x58: the table of a second base class; func_00207F90 gets this part */
    void *scene;            /* 0x5C */
    f32 delay;              /* 0x60: seconds until it begins */
    bool f64;               /* 0x64: calls func_0010BC58 when it begins */
    bool stopsOthers;       /* 0x65: the scene has the camera, the other objects stand still */
    bool playing;           /* 0x66 */

    boss_Cutin(const char *name, bool f64, f32 delay);
    virtual ~boss_Cutin() throw();
    virtual void draw();
    virtual void update();
    virtual void virtual_2C();  /* stops the other objects and turns the sound down */
    virtual bool virtual_30();  /* the end of it: false once the others may run again */
};

/* sizeof is 0x70. */

#endif
