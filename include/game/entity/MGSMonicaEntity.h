#ifndef GAME_ENTITY_MGSMONICAENTITY_H
#define GAME_ENTITY_MGSMONICAENTITY_H

#include "game/entity.h"

/* A security camera on a wall. */
typedef struct MGSMonicaCamera {
    SimdVector lens[4];       /* matrix */
    s16 effect, generation;     /* 0x40 */
    s32 effectKind;             /* 0x44 */
    u8 pad48[8];
    SimdOctaword name;        /* 0x50 */
    SimdVector position;      /* 0x70 */
    SimdVector forward;       /* 0x80 */
    SimdVector aim;           /* 0x90 */
    SimdVector lensPosition;  /* 0xA0 */
    SimdVector target;        /* 0xB0: the player when it is seen */
    u8 padC0[8];
    void *model;                /* 0xC8 */
    f32 limit;                  /* 0xCC */
    f32 angle;                  /* 0xD0 */
    f32 range;                  /* 0xD4: half the angle that it sees, in degrees */
    f32 speed;                  /* 0xD8 */
    f32 distance;               /* 0xDC */
    struct MGSMonicaCamera *next;      /* 0xE0 */
    s32 health;                 /* 0xE4 */
    u32 flags;                  /* 0xE8: 1 = sees the player, 0x8000 = broken */
} MGSMonicaCamera;

/* Runs all security cameras of the stage; their list is a global one (D_00693C84). Size 0x60. */
#ifdef __cplusplus
struct MGSMonicaEntity : Entity {
#else
typedef struct MGSMonicaEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
#ifdef __cplusplus

    MGSMonicaEntity();
    virtual ~MGSMonicaEntity() throw();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} MGSMonicaEntity;
#endif

#endif
