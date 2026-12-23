#ifndef GAME_ENTITY_BULLETENTITY_006B4688_H
#define GAME_ENTITY_BULLETENTITY_006B4688_H

#include "game/entity.h"

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct BulletEntity_006B4688Transform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What the object is made from. 0x300 bytes. */
struct BulletEntity_006B4688Settings {
    simd::Octaword name;
    simd::Vector position;      /* 0x020 */
    simd::Vector velocity;      /* 0x030 */
    u8 pad040[0x260 - 0x40];
    simd::Octaword effect;      /* 0x260: starts with the second frame, or empty */
    u8 pad280[0x2C0 - 0x280];
    f32 floor;                  /* 0x2C0: it ends below this height */
    u8 pad2C4[0x2D0 - 0x2C4];
    simd::Octaword model;       /* 0x2D0, or empty */
    u8 pad2F0[0x300 - 0x2F0];
};

/* A shot that flies in a curve. 0x430 bytes. */
struct BulletEntity_006B4688 : Entity {
    u8 pad58[0x60 - 0x58];
    BulletEntity_006B4688Settings settings;     /* 0x60 */
    BulletEntity_006B4688Transform transform;   /* 0x360 */
    simd::Vector velocity;      /* 0x3D0 */
    simd::Vector gravity;       /* 0x3E0 */
    s32 frames;                 /* 0x3F0 */
    f32 time;                   /* 0x3F4 */
    bool moved;                 /* 0x3F8 */
    simd::Vector lastPosition;  /* 0x400 */
    simd::Vector movement;      /* 0x410: since the last frame */
    void *model;                /* 0x420, or 0 */

    BulletEntity_006B4688();
    virtual ~BulletEntity_006B4688() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};

#endif
