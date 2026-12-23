#ifndef GAME_ENTITY_LIMITCAMERAENTITY_H
#define GAME_ENTITY_LIMITCAMERAENTITY_H

#include "game/entity.h"

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct LimitCameraEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What the object is made from. 0x90 bytes. */
struct LimitCameraEntitySettings {
    simd::Octaword name;    /* also the one of its camera */
    simd::Octaword area;    /* 0x20: name of the transform of the area */
    bool follows[3];        /* 0x40: x, y, z: follow the player, or stay at the fixed place */
    f32 offset[3];          /* 0x44: of the camera, or all 0 */
    f32 target[3];          /* 0x50: where it looks, from the place that follows */
    u8 pad5C[4];
    simd::Octaword place;   /* 0x60: name of a transform for the camera, or empty */
    f32 blendIn, blendOut;  /* 0x80: time to and from the camera */
    u8 pad88[0x90 - 0x88];
};

/* A camera of the stage that is used while the player is in an area. 0x1E0 bytes. */
struct LimitCameraEntity : Entity {
    u8 pad58[0x60 - 0x58];
    LimitCameraEntitySettings settings; /* 0x60 */
    simd::Vector areaPosition, areaRotation, areaScale; /* 0xF0 */
    f32 touchTime;                      /* 0x120: since the player was in the area */
    s32 step;                           /* 0x124: 0 off, 1 waits until the views are alike, 2 on */
    bool started;                       /* 0x128 */
    void *camera;                       /* 0x12C */
    simd::Vector origin;                /* 0x130: the player when the camera was switched on */
    simd::Vector offset;                /* 0x140: of the camera from there */
    u8 pad150[0x160 - 0x150];
    LimitCameraEntityTransform place;   /* 0x160: from settings.place */
    s32 messages[2];                    /* 0x1D0: query("MessagePipe") */
    bool hasArea;                       /* 0x1D8 */
    bool alike;                         /* 0x1D9: the views came close enough */
    bool placed;                        /* 0x1DA: origin and offset are set */
    bool sensor;                        /* 0x1DB: messages "sensor_on" and "sensor_off"; off, the area has no shape */

    LimitCameraEntity();
    virtual ~LimitCameraEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void update();
};

#endif
