#ifndef GAME_ENTITY_EXPLOADEENTITY_H
#define GAME_ENTITY_EXPLOADEENTITY_H

#include "game/entity.h"

/* One record of the table "w_explosion.exdb". */
struct ExploadeEntityParams {
    u8 pad00[0x20];
    u128 hitKind;               /* 0x20 */
    u8 pad30[0x10];
    simd::Octaword hitEffect;   /* 0x40 */
    simd::Octaword startEffect; /* 0x60 */
    simd::Octaword hitSound;    /* 0x80 */
    simd::Octaword startSound;  /* 0xA0 */
    f32 minCosine;              /* 0xC0 */
    f32 power;                  /* 0xC4 */
    f32 scale;                  /* 0xC8 */
    f32 duration;               /* 0xCC */
    f32 endRadius, startRadius; /* 0xD0, 0xD4 */
};

/* A blast: a sphere that grows and hits what is in it. */
struct ExploadeEntity : Entity {
    f32 time;                           /* 0x58 */
    f32 duration;                       /* 0x5C */
    f32 radius;                         /* 0x60: now */
    f32 startRadius, endRadius;         /* 0x64, 0x68 */
    u8 pad6C[4];
    simd::Vector location;              /* 0x70 */
    simd::Vector direction;             /* 0x80 */
    f32 minCosine;                      /* 0x90: it hits only what is this far in front; below -0.8: everything */
    Entity *source;                     /* 0x94: it does not hit him */
    s64 serial;                         /* 0x98 */
    bool wallsStopIt;                   /* 0xA0 */
    u8 padA1[3];
    ExploadeEntityParams *params;       /* 0xA4 */
    u8 padA8[8];

    ExploadeEntity();
    virtual ~ExploadeEntity() throw();
    virtual void onKill();
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};  /* 0xB0 */

#endif
