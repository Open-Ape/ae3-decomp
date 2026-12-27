#ifndef GAME_ENTITY_SHOCKWAVEENTITY_H
#define GAME_ENTITY_SHOCKWAVEENTITY_H

#include "game/entity.h"

/* One record of the table "w_shockwave.exdb". */
typedef struct ShockWaveEntityParams {
    u8 pad00[0x20];
    SimdOctaword hitKind;     /* 0x20: the first 16 bytes count */
    SimdOctaword effect;      /* 0x40: or empty */
    SimdOctaword model;       /* 0x60: or empty */
    f32 power;                  /* 0x80 */
    f32 endRatio;               /* 0x84 */
    f32 endRadius;              /* 0x88 */
    f32 duration;               /* 0x8C */
    f32 startRatio;             /* 0x90 */
    f32 startRadius;            /* 0x94 */
} ShockWaveEntityParams;

/* An object that touched one of the two shapes. */
typedef struct ShockWaveEntityTouch {
    struct Entity *target;
    s32 part;
} ShockWaveEntityTouch;

typedef struct ShockWaveEntityTouches {
    ShockWaveEntityTouch *first, *last, *end;
} ShockWaveEntityTouches;

/* A shock wave: a ring that grows and hits what is in it. */
#ifdef __cplusplus
struct ShockWaveEntity : Entity {
#else
typedef struct ShockWaveEntity {
    ENTITY_FIELDS
#endif
    f32 time;                           /* 0x58 */
    f32 duration;                       /* 0x5C */
    f32 startRadius, endRadius;         /* 0x60, 0x64 */
    f32 startRatio, endRatio;           /* 0x68, 0x6C */
    f32 innerRadius, outerRadius;       /* 0x70, 0x74: now; only what is between them is hit */
    f32 ratio;                          /* 0x78: innerRadius / outerRadius */
    f32 power;                          /* 0x7C */
    b8 f80;
    u8 pad81[0x90 - 0x81];
    SimdVector location;                /* 0x90 */
    Entity *source;                     /* 0xA0: it does not hit him */
    u8 padA4[0xA8 - 0xA4];
    s64 serial;                         /* 0xA8 */
    SimdOctaword hitKind;               /* 0xB0 */
    SimdOctaword effectName;            /* 0xD0 */
    ShockWaveEntityTouches inner;       /* 0xF0: what touched the inner shape in this frame ... */
    ShockWaveEntityTouches outer;       /* 0xFC: ... and the outer one */
    void *model;                        /* 0x108 */
    u16 effect[2];                      /* 0x10C: handle */
#ifdef __cplusplus

    ShockWaveEntity();
    virtual ~ShockWaveEntity() throw();
    virtual void onKill();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};
#else
} ShockWaveEntity;
#endif
 /* 0x110 */

#endif
