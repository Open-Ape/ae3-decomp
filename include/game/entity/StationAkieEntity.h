#ifndef GAME_ENTITY_STATIONAKIEENTITY_H
#define GAME_ENTITY_STATIONAKIEENTITY_H

#include "game/entity.h"

/* The character "npc_aki" at the station. Its head turns to the player. */
#ifdef __cplusplus
struct StationAkieEntity : Entity {
#else
typedef struct StationAkieEntity {
    ENTITY_FIELDS
#endif
    s32 frames;                         /* 0x58 */
    f32 f5C;
    const void *stationChar;            /* 0x60: query("stationCharIf") */
    struct StationAkieEntity *stationCharOwner; /* 0x64: itself */
    u8 pad68[0x70 - 0x68];
    SimdOctaword animation;             /* 0x70: starts again when it is over */
    f32 turn;                           /* 0x90: angle to the player */
    b8 still;                           /* 0x94: does not turn */
    void *actor;                        /* 0x98: the model with its animations */
    s32 spineBone, neckBone, headBone;  /* 0x9C: "jnt_spin2", "jnt_neck", "jnt_head" */
    u8 padA8[0xB0 - 0xA8];
#ifdef __cplusplus

    StationAkieEntity();
    virtual ~StationAkieEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void preDraw();
    virtual void update();
};
#else
} StationAkieEntity;
#endif
                                     /* 0xB0 */

#endif
