#ifndef GAME_ENTITY_EXPLOADEENTITY_H
#define GAME_ENTITY_EXPLOADEENTITY_H

#include "game/entity.h"

/* One record of the table "w_explosion.exdb". */
typedef struct ExploadeEntityParams {
    u8 pad00[0x20];
    u128 hitKind;               /* 0x20 */
    u8 pad30[0x10];
    SimdOctaword hitEffect;   /* 0x40 */
    SimdOctaword startEffect; /* 0x60 */
    SimdOctaword hitSound;    /* 0x80 */
    SimdOctaword startSound;  /* 0xA0 */
    f32 minCosine;              /* 0xC0 */
    f32 power;                  /* 0xC4 */
    f32 scale;                  /* 0xC8 */
    f32 duration;               /* 0xCC */
    f32 endRadius, startRadius; /* 0xD0, 0xD4 */
} ExploadeEntityParams;

/* A blast: a sphere that grows and hits what is in it. */
#ifdef __cplusplus
struct ExploadeEntity : Entity {
#else
typedef struct ExploadeEntity {
    ENTITY_FIELDS
#endif
    f32 time;                           /* 0x58 */
    f32 duration;                       /* 0x5C */
    f32 radius;                         /* 0x60: now */
    f32 startRadius, endRadius;         /* 0x64, 0x68 */
    u8 pad6C[0x70 - 0x6C];
    SimdVector location;                /* 0x70 */
    SimdVector direction;               /* 0x80 */
    f32 minCosine;                      /* 0x90: it hits only what is this far in front; below -0.8: everything */
    Entity *source;                     /* 0x94: it does not hit him */
    s64 serial;                         /* 0x98 */
    b8 wallsStopIt;                     /* 0xA0 */
    ExploadeEntityParams *params;       /* 0xA4 */
    u8 padA8[0xB0 - 0xA8];
#ifdef __cplusplus

    ExploadeEntity();
    virtual ~ExploadeEntity() throw();
    virtual void onKill();
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};
#else
} ExploadeEntity;
#endif
 /* 0xB0 */

#endif
