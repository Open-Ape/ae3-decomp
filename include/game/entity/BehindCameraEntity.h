#ifndef GAME_ENTITY_BEHINDCAMERAENTITY_H
#define GAME_ENTITY_BEHINDCAMERAENTITY_H

#include "game/entity.h"

/* A camera that follows the view with two offsets; messages switch it on and off. 0xC0 bytes. */
struct BehindCameraEntity : Entity {
    u8 pad58[0x60 - 0x58];
    simd::Octaword cameraName;      /* 0x60 */
    f32 startX, startY, startZ;     /* 0x80 */
    f32 endX, endY, endZ;           /* 0x8C */
    f32 fadeIn, fadeOut;            /* 0x98 */
    bool on;                        /* 0xA0: messages "on" and "off" */
    s32 frames;                     /* 0xA4 */
    void *camera;                   /* 0xA8 */
    s32 messages[2];                /* 0xAC: query("MessagePipe") */

    BehindCameraEntity();
    virtual ~BehindCameraEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};

#endif
