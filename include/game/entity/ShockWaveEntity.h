#ifndef GAME_ENTITY_SHOCKWAVEENTITY_H
#define GAME_ENTITY_SHOCKWAVEENTITY_H

#include "game/entity.h"

/* One record of the table "w_shockwave.exdb". */
struct ShockWaveEntityParams {
    u8 pad00[0x20];
    simd::Octaword hitKind;     /* 0x20: the first 16 bytes count */
    simd::Octaword effect;      /* 0x40: or empty */
    simd::Octaword model;       /* 0x60: or empty */
    f32 power;                  /* 0x80 */
    f32 endRatio;               /* 0x84 */
    f32 endRadius;              /* 0x88 */
    f32 duration;               /* 0x8C */
    f32 startRatio;             /* 0x90 */
    f32 startRadius;            /* 0x94 */
};

/* An object that touched one of the two shapes. */
struct ShockWaveEntityTouch {
    Entity *target;
    s32 part;
};

struct ShockWaveEntityTouches {
    ShockWaveEntityTouch *first, *last, *end;
};

/* A shock wave: a ring that grows and hits what is in it. */
struct ShockWaveEntity : Entity {
    f32 time;                           /* 0x58 */
    f32 duration;                       /* 0x5C */
    f32 startRadius, endRadius;         /* 0x60, 0x64 */
    f32 startRatio, endRatio;           /* 0x68, 0x6C */
    f32 innerRadius, outerRadius;       /* 0x70, 0x74: now; only what is between them is hit */
    f32 ratio;                          /* 0x78: innerRadius / outerRadius */
    f32 power;                          /* 0x7C */
    bool f80;
    u8 pad81[0xF];
    simd::Vector location;              /* 0x90 */
    Entity *source;                     /* 0xA0: it does not hit him */
    u8 padA4[4];
    s64 serial;                         /* 0xA8 */
    simd::Octaword hitKind;             /* 0xB0 */
    simd::Octaword effectName;          /* 0xD0 */
    ShockWaveEntityTouches inner;       /* 0xF0: what touched the inner shape in this frame ... */
    ShockWaveEntityTouches outer;       /* 0xFC: ... and the outer one */
    void *model;                        /* 0x108 */
    u16 effect[2];                      /* 0x10C: handle */

    ShockWaveEntity();
    virtual ~ShockWaveEntity() throw();
    virtual void onKill();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};  /* 0x110 */

#endif
