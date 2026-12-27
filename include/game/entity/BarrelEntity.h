#ifndef GAME_ENTITY_BARRELENTITY_H
#define GAME_ENTITY_BARRELENTITY_H

#include "game/entity.h"

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
struct BarrelEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* A tremble of the model after a hit (boss_ColorFlash_start starts it, boss_ColorFlash_update moves it on). */
struct BarrelEntityShake {
    const void *vtable;
    u8 pad04[0xC];
    simd::Vector offset;
    s32 active;
    s32 f24;
    f32 f28, f2C;
    s32 f30, f34;
};

/* What the object is made from. 0xF0 bytes. */
struct BarrelEntitySettings {
    simd::Octaword f00;
    simd::Octaword name;    /* 0x20 */
    simd::Octaword model;   /* 0x40 */
    simd::Octaword f60;
    simd::Octaword path;    /* 0x80 */
    f32 rate;               /* 0xA0: speed along the path */
    f32 bounce;             /* 0xA4 */
    f32 radius;             /* 0xA8 */
    u8 fixedAxis;           /* 0xAC: BarrelEntity_getPathMatrix makes the matrix; otherwise it rolls about its own axis */
    f32 shapeScale;         /* 0xB0: shadow_addBelow gets twice the radius times this */
    u8 padB4[0xC0 - 0xB4];
    simd::Octaword shape;   /* 0xC0: name of its collision shape, or empty */
    f32 spin;               /* 0xE0: speed of the rolling */
    u8 padE4[0xF0 - 0xE4];
};

/* A barrel that rolls and jumps along a path and breaks when it is hit. 0x2D0 bytes. */
struct BarrelEntity : Entity {
    f32 hitTime;                        /* 0x58: since the last hit */
    f32 pathTime;                       /* 0x5C: place on the path */
    BarrelEntitySettings settings;      /* 0x60 */
    s32 pathId;                         /* 0x150 */
    void *path;                         /* 0x154 */
    f32 height, fallSpeed, gravity;     /* 0x158 */
    BarrelEntityTransform transform;    /* 0x170 */
    bool drawn;                         /* 0x1E0: preDraw ran */
    s32 frames;                         /* 0x1E4 */
    bool broken;                        /* 0x1E8 */
    void *model;                        /* 0x1EC */
    BarrelEntityTransform previous;     /* 0x1F0: transform of the frame before */
    simd::Vector rotation;              /* 0x260: turns it into the direction of its way */
    f32 time;                           /* 0x270 */
    void *f274;
    void *shape;                        /* 0x278: collision shape of settings.shape, or 0 */
    void *damage;                       /* 0x27C: the last hit, or 0 */
    void *reactions;                    /* 0x280: reactions of "breakable" to the kinds of hits */
    s32 hitPoints;                      /* 0x284: "hp" of the configuration */
    BarrelEntityShake shake __attribute__((aligned(16))); /* 0x290 */

    BarrelEntity();
    virtual ~BarrelEntity() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};

#endif
