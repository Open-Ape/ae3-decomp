#ifndef GAME_ENTITY_ROUNDCAMERAENTITY_H
#define GAME_ENTITY_ROUNDCAMERAENTITY_H

#include "game/entity.h"

/* What query("Trigger") returns: a switch with its own table. */
struct RoundCameraEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 time;
    bool next;              /* preDraw copies it to on */
};

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct RoundCameraEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What the object is made from. 0xB0 bytes. */
struct RoundCameraEntitySettings {
    simd::Octaword name;
    f32 x, y, z;                    /* 0x20: "ring_center_x", ... */
    f32 height;                     /* 0x2C */
    f32 touchRadius;                /* 0x30 */
    f32 cameraRadius;               /* 0x34 */
    f32 cameraHeight;               /* 0x38: "ring_offset_h_camera" */
    RoundCameraEntityTransform transform; /* 0x40: its position is the center */
};

/* A camera that goes round a cylinder in the stage. */
struct RoundCameraEntity : Entity {
    u8 pad58[8];
    RoundCameraEntitySettings settings; /* 0x060 */
    RoundCameraEntityTrigger trigger;   /* 0x110 */
    void *states;                       /* 0x128: state machine */
    void *camera;                       /* 0x12C */
    u8 pad130[0x10];
    RoundCameraEntityTransform transform; /* 0x140 */
    f32 time;                           /* 0x1B0 */

    RoundCameraEntity();
    virtual ~RoundCameraEntity() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};                                      /* 0x1C0 */

#endif
