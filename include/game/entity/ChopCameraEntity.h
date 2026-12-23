#ifndef GAME_ENTITY_CHOPCAMERAENTITY_H
#define GAME_ENTITY_CHOPCAMERAENTITY_H

#include "game/entity.h"

struct ChopCameraEntityView;

/* What the object is made from: the settings of new_ent("ChopCamera", ...). 0x70 bytes. */
struct ChopCameraEntitySettings {
    simd::Octaword name;
    f32 offset[3];                  /* 0x20 */
    f32 targetOffset[3];            /* 0x2C */
    f32 timeEnabled;                /* 0x38: how long the change to this camera takes */
    f32 timeDisabled;               /* 0x3C: how long the change back takes */
    simd::Octaword target;          /* 0x40: "look_at_target" */
    f32 fixedHeight;                /* 0x60: "y_fix" */
};

/* A camera that the messages "on" and "off" switch. 0xF0 bytes. */
struct ChopCameraEntity : Entity {
    u8 pad58[0x60 - 0x58];
    ChopCameraEntitySettings settings; /* 0x60 */
    bool active;                    /* 0xD0 */
    s32 frames;                     /* 0xD4 */
    void *camera;                   /* 0xD8 */
    s32 messages[2];                /* 0xDC: query("MessagePipe") */
    ChopCameraEntityView **views, **viewsEnd, **viewsLimit; /* 0xE4: ten, or 0; the last active one places the camera */

    ChopCameraEntity(const ChopCameraEntitySettings &settings);
    virtual ~ChopCameraEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};

#endif
