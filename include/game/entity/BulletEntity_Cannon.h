#ifndef GAME_ENTITY_BULLETENTITY_CANNON_H
#define GAME_ENTITY_BULLETENTITY_CANNON_H

#include "game/entity.h"

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct BulletEntity_CannonTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} BulletEntity_CannonTransform;

/* What the object is made from. 0x300 bytes. */
typedef struct BulletEntity_CannonSettings {
    SimdOctaword name;
    SimdVector position;      /* 0x020 */
    SimdVector velocity;      /* 0x030 */
    u8 pad040[0x260 - 0x40];
    SimdOctaword effect;      /* 0x260: starts with the second frame, or empty */
    u8 pad280[0x2C0 - 0x280];
    f32 floor;                  /* 0x2C0: it ends below this height */
    u8 pad2C4[0x2D0 - 0x2C4];
    SimdOctaword model;       /* 0x2D0, or empty */
    u8 pad2F0[0x300 - 0x2F0];
} BulletEntity_CannonSettings;

/* A shot that flies in a curve. 0x430 bytes. */
#ifdef __cplusplus
struct BulletEntity_Cannon : Entity {
#else
typedef struct BulletEntity_Cannon {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    BulletEntity_CannonSettings settings;     /* 0x60 */
    BulletEntity_CannonTransform transform;   /* 0x360 */
    SimdVector velocity;        /* 0x3D0 */
    SimdVector gravity;         /* 0x3E0 */
    s32 frames;                 /* 0x3F0 */
    f32 time;                   /* 0x3F4 */
    b8 moved;                   /* 0x3F8 */
    u8 pad3F9[0x400 - 0x3F9];
    SimdVector lastPosition;    /* 0x400 */
    SimdVector movement;        /* 0x410: since the last frame */
    void *model;                /* 0x420, or 0 */
    u8 pad424[0x430 - 0x424];
#ifdef __cplusplus

    BulletEntity_Cannon();
    virtual ~BulletEntity_Cannon() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};
#else
} BulletEntity_Cannon;
#endif

#endif
