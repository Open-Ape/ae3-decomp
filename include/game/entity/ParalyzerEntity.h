#ifndef GAME_ENTITY_PARALYZERENTITY_H
#define GAME_ENTITY_PARALYZERENTITY_H

#include "game/entity.h"

/* One record of the table "w_Paralyzer.exdb". */
struct ParalyzerEntityParams {
    u8 pad00[0x40];
    simd::Octaword hitEffect;   /* 0x40 */
    simd::Octaword startEffect; /* 0x60 */
    u8 pad80[0x40];
    simd::Octaword trailEffect; /* 0xC0 */
    u8 padE0[0x20];
    simd::Octaword hitSound;    /* 0x100 */
    simd::Octaword startSound;  /* 0x120 */
    u8 pad140[0x20];
    simd::Octaword flySound;    /* 0x160 */
    u8 pad180[8];
    f32 distance;               /* 0x188: how far it reaches */
    f32 heartTime;              /* 0x18C: how long one heart is visible */
    f32 radius;                 /* 0x190: of the beam, and scale of the effects */
    f32 speed;                  /* 0x194 */
    s32 action;                 /* 0x198: for the player's state */
    u8 pad19C[4];
};  /* 0x1A0 */

/* What query("weapon") gives to others: which shot this is and what happened to it last (func_00239494 writes the event). */
struct ParalyzerEntityLink {
    s32 shot;               /* 5 */
    ParalyzerEntityParams *params;
    u32 event;              /* 1: its time is over, 2: it hit an object, 3: it hit a wall, 4: it was hit */
    Entity *target;         /* what it hit */
    void *listener;         /* gets the events, or 0 (func_0023944C) */
};

/* A paralyzing beam: four hearts that fly one behind the other and stop the player. */
struct ParalyzerEntity : Entity {
    f32 flightTime;                     /* 0x58: params->distance / params->speed */
    f32 time;                           /* 0x5C */
    simd::Vector tip;                   /* 0x60: how far the beam is */
    u8 pad70[0x10];
    simd::Vector start;                 /* 0x80 */
    simd::Vector f90;                   /* 0x90: set to start */
    simd::Vector direction;             /* 0xA0 */
    f32 speed;                          /* 0xB0 */
    u8 padB4[4];
    u8 caught;                          /* 0xB8: 1: it stopped the player in this frame */
    u8 padB9[3];
    ParalyzerEntityParams *params;      /* 0xBC */
    ParalyzerEntityParams *ownParams;   /* 0xC0: a copy that others may change, made by the first query */
    ParalyzerEntityLink link;           /* 0xC4 */
    void *models[4];                    /* 0xD8: the hearts */
    u8 padE8[8];
    simd::Vector points[4];             /* 0xF0: where they are */
    f32 sizes[4];                       /* 0x130 */
    u16 trail[2];                       /* 0x140: handle of the trail effect */
    s32 sound;                          /* 0x144: the sound of the flight */
    void *source;                       /* 0x148 */
    u8 pad14C[4];
    s64 serial;                         /* 0x150 */
    u8 pad158[8];

    ParalyzerEntity();
    virtual ~ParalyzerEntity() throw();
    virtual void *query(u128 part);
    virtual void onKill();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};  /* 0x160 */

#endif
