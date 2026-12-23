#ifndef GAME_ENTITY_BARENTITY_H
#define GAME_ENTITY_BARENTITY_H

#include "game/entity.h"

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct BarEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What the object is made from. 0xB0 bytes. */
struct BarEntitySettings {
    simd::Octaword f00;
    simd::Octaword name;        /* 0x20 */
    simd::Octaword place;       /* 0x40: name of its transform */
    simd::Octaword f60;
    simd::Octaword condition;   /* 0x80: the bar works only while this holds, or empty */
    f32 cameraLimit;            /* 0xA0: it has its own camera if this is not negative */
    u8 padA4[0xB0 - 0xA4];
};

/* A bar the player can hold on to and swing. 0x4A0 bytes. */
struct BarEntity : Entity {
    u8 pad58[0x60 - 0x58];
    BarEntitySettings settings;         /* 0x60 */
    BarEntityTransform transform;       /* 0x110 */
    void *model;                        /* 0x180, or 0 */
    BarEntityTransform grip;            /* 0x190: where the player took it */
    BarEntityTransform lower, upper;    /* 0x200: the two ends */
    f32 gripRatio;                      /* 0x2E0: grip between lower and upper, 0 to 1 */
    void *items[3];                     /* 0x2E4 */
    f32 blockTime;                      /* 0x2F0: counts down; no hit test before 0. query("bar_release") returns its address */
    f32 blockLength;                    /* 0x2F4: 0.8 */
    f32 f2F8;                           /* counts up */
    bool f2FC;
    f32 freeTime;                       /* 0x300: since the player let go */
    f32 f304;
    f32 f308;                           /* counts up */
    void *camera;                       /* 0x30C, or 0 */
    void *cameraTarget;                 /* 0x310 */
    BarEntityTransform cameraMarker;    /* 0x320 */
    BarEntityTransform cameraPlace, cameraAim; /* 0x390 */
    bool f470;
    simd::Vector cameraPosition;        /* 0x480 */
    s32 f490;

    BarEntity();
    virtual ~BarEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};

#endif
