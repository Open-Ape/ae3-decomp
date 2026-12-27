#ifndef GAME_ENTITY_TRAPSINGLEENTITY_H
#define GAME_ENTITY_TRAPSINGLEENTITY_H

#include "game/entity.h"

/* The virtual table is in the data of the game. */
#pragma interface

/* The one object with the name "single": it holds parts that all objects share, query gives them out. */
#ifdef __cplusplus
struct TrapSingleEntity : Entity {
#else
typedef struct TrapSingleEntity {
    ENTITY_FIELDS
#endif
    s32 frames;             /* 0x58 */
    f32 clock;              /* 0x5C: counts up by 1 */
    f32 time;               /* 0x60: copy of clock; query("iTrapTracker") */
    s32 argBreak;           /* 0x64: query("iArgBreak") */
    s32 dashBallHolder;     /* 0x68: query("iDashBallHolder") */
    s32 fogParamHolder[2];  /* 0x6C: query("iFogParamHolder") */
    s32 lightHolder[2];     /* 0x74: query("iLightHolder") */
    s32 spring[2];          /* 0x7C: query("iSpring") */
    s32 f84, f88, f8C;      /* begin, end and limit of a vector */
    s32 f90, f94, f98;      /* another one */
    u8 pad9C[0x8A0 - 0x9C];
    b8 f8A0;
    s32 messages[2];        /* 0x8A4: query("MessagePipe") */
    u8 pad8AC[0x8B0 - 0x8AC];
#ifdef __cplusplus

    TrapSingleEntity();
    virtual ~TrapSingleEntity() throw();
    virtual void *query(u128 part);
    virtual void draw();
    virtual void update();
};
#else
} TrapSingleEntity;
#endif

#endif
