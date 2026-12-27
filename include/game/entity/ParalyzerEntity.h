#ifndef GAME_ENTITY_PARALYZERENTITY_H
#define GAME_ENTITY_PARALYZERENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* One record of the table "w_Paralyzer.exdb". */
typedef struct ParalyzerEntityParams {
    u8 pad00[0x40];
    SimdOctaword hitEffect;   /* 0x40 */
    SimdOctaword startEffect; /* 0x60 */
    u8 pad80[0x40];
    SimdOctaword trailEffect; /* 0xC0 */
    u8 padE0[0x20];
    SimdOctaword hitSound;    /* 0x100 */
    SimdOctaword startSound;  /* 0x120 */
    u8 pad140[0x20];
    SimdOctaword flySound;    /* 0x160 */
    u8 pad180[8];
    f32 distance;               /* 0x188: how far it reaches */
    f32 heartTime;              /* 0x18C: how long one heart is visible */
    f32 radius;                 /* 0x190: of the beam, and scale of the effects */
    f32 speed;                  /* 0x194 */
    s32 action;                 /* 0x198: for the player's state */
    u8 pad19C[4];
} ParalyzerEntityParams;  /* 0x1A0 */

/* A paralyzing beam: four hearts that fly one behind the other and stop the player. */
#ifdef __cplusplus
struct ParalyzerEntity : Entity {
#else
typedef struct ParalyzerEntity {
    ENTITY_FIELDS
#endif
    f32 flightTime;                     /* 0x58: params->distance / params->speed */
    f32 time;                           /* 0x5C */
    SimdVector tip;                     /* 0x60: how far the beam is */
    u8 pad70[0x80 - 0x70];
    SimdVector start;                   /* 0x80 */
    SimdVector f90;                     /* 0x90: set to start */
    SimdVector direction;               /* 0xA0 */
    f32 speed;                          /* 0xB0 */
    u8 padB4[0xB8 - 0xB4];
    u8 caught;                          /* 0xB8: 1: it stopped the player in this frame */
    ParalyzerEntityParams *params;      /* 0xBC */
    ParalyzerEntityParams *ownParams;   /* 0xC0: a copy that others may change, made by the first query */
#ifdef __cplusplus
    WeaponPart link;                    /* 0xC4 */
#else
    u8 link[0x14];
#endif
    void *models[4];                    /* 0xD8: the hearts */
    u8 padE8[0xF0 - 0xE8];
    SimdVector points[4];               /* 0xF0: where they are */
    f32 sizes[4];                       /* 0x130 */
    u16 trail[2];                       /* 0x140: handle of the trail effect */
    s32 sound;                          /* 0x144: the sound of the flight */
    void *source;                       /* 0x148 */
    u8 pad14C[0x150 - 0x14C];
    s64 serial;                         /* 0x150 */
    u8 pad158[0x160 - 0x158];
#ifdef __cplusplus

    ParalyzerEntity();
    virtual ~ParalyzerEntity() throw();
    virtual void *query(u128 part);
    virtual void onKill();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} ParalyzerEntity;
#endif
 /* 0x160 */

#endif
