#ifndef GAME_ENTITY_MGSMMISSILEENTITY_H
#define GAME_ENTITY_MGSMMISSILEENTITY_H

#include "game/entity.h"

typedef struct MGSMMissileHandle {
    s16 id, generation;
} MGSMMissileHandle;

/* A homing missile of the metal boss. Size 0xF0. */
#ifdef __cplusplus
struct MGSMMissileEntity : Entity {
#else
typedef struct MGSMMissileEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    SimdVector previous;        /* 0x60: where it was in the last frame */
    SimdVector current;         /* 0x70 */
    SimdVector direction;       /* 0x80 */
    SimdVector spread;          /* 0x90: how it misses the target, renewed every 0.4 seconds */
    SimdVector target;          /* 0xA0 */
    SimdVector ground;          /* 0xB0: below the target; the two marks are drawn there */
    void *missileModel;         /* 0xC0 */
    void *markModel;            /* 0xC4 */
    void *turningMarkModel;     /* 0xC8 */
    MGSMMissileHandle jet;      /* 0xCC: effect */
    Entity *owner;              /* 0xD0 */
    f32 timer;                  /* 0xD4 */
    f32 life;                   /* 0xD8: seconds */
    s16 phase;                  /* 0xDC: 0 = start, 1 = new spread, 2 = follow the target */
    u16 flags;                  /* 0xDE: 1 = explode, 2 = near the target, no more turning */
    f32 speed;                  /* 0xE0: per frame */
    f32 markScale;              /* 0xE4 */
    f32 markAngle;              /* 0xE8 */
    s32 sound;                  /* 0xEC */
#ifdef __cplusplus

    MGSMMissileEntity();
    virtual ~MGSMMissileEntity() throw();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};
#else
} MGSMMissileEntity;
#endif

#endif
