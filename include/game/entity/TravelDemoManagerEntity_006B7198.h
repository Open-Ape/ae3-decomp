#ifndef GAME_ENTITY_TRAVELDEMOMANAGERENTITY_006B7198_H
#define GAME_ENTITY_TRAVELDEMOMANAGERENTITY_006B7198_H

#include "game/entity.h"

/* The character "npc_aki" at the station. Its head turns to the player. */
struct TravelDemoManagerEntity_006B7198 : Entity {
    s32 frames;                         /* 0x58 */
    f32 f5C;
    const void *stationChar;            /* 0x60: query("stationCharIf") */
    TravelDemoManagerEntity_006B7198 *stationCharOwner; /* 0x64: itself */
    simd::Octaword animation;           /* 0x70: starts again when it is over */
    f32 turn;                           /* 0x90: angle to the player */
    bool still;                         /* 0x94: does not turn */
    void *actor;                        /* 0x98: the model with its animations */
    s32 spineBone, neckBone, headBone;  /* 0x9C: "jnt_spin2", "jnt_neck", "jnt_head" */

    TravelDemoManagerEntity_006B7198();
    virtual ~TravelDemoManagerEntity_006B7198() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void preDraw();
    virtual void update();
};                                      /* 0xB0 */

#endif
