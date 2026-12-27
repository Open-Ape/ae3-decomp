#ifndef GAME_ENTITY_BEHINDCAMERAENTITY_H
#define GAME_ENTITY_BEHINDCAMERAENTITY_H

#include "game/entity.h"

/* A camera that follows the view with two offsets; messages switch it on and off. 0xC0 bytes. */
#ifdef __cplusplus
struct BehindCameraEntity : Entity {
#else
typedef struct BehindCameraEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    SimdOctaword cameraName;        /* 0x60 */
    f32 startX, startY, startZ;     /* 0x80 */
    f32 endX, endY, endZ;           /* 0x8C */
    f32 fadeIn, fadeOut;            /* 0x98 */
    b8 on;                          /* 0xA0: messages "on" and "off" */
    s32 frames;                     /* 0xA4 */
    void *camera;                   /* 0xA8 */
    s32 messages[2];                /* 0xAC: query("MessagePipe") */
    u8 padB4[0xC0 - 0xB4];
#ifdef __cplusplus

    BehindCameraEntity();
    virtual ~BehindCameraEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};
#else
} BehindCameraEntity;
#endif

#endif
