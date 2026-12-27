#ifndef GAME_ENTITY_ROUNDCAMERAENTITY_H
#define GAME_ENTITY_ROUNDCAMERAENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct RoundCameraEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} RoundCameraEntityTransform;

/* What the object is made from. 0xB0 bytes. */
typedef struct RoundCameraEntitySettings {
    SimdOctaword name;
    f32 x, y, z;                    /* 0x20: "ring_center_x", ... */
    f32 height;                     /* 0x2C */
    f32 touchRadius;                /* 0x30 */
    f32 cameraRadius;               /* 0x34 */
    f32 cameraHeight;               /* 0x38: "ring_offset_h_camera" */
    RoundCameraEntityTransform transform; /* 0x40: its position is the center */
} RoundCameraEntitySettings;

/* A camera that goes round a cylinder in the stage. */
#ifdef __cplusplus
struct RoundCameraEntity : Entity {
#else
typedef struct RoundCameraEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    RoundCameraEntitySettings settings; /* 0x060 */
#ifdef __cplusplus
    TriggerPart trigger;                /* 0x110 */
#else
    u8 trigger[0x18];
#endif
    void *states;                       /* 0x128: state machine */
    void *camera;                       /* 0x12C */
    u8 pad130[0x140 - 0x130];
    RoundCameraEntityTransform transform; /* 0x140 */
    f32 time;                           /* 0x1B0 */
    u8 pad1B4[0x1C0 - 0x1B4];
#ifdef __cplusplus

    RoundCameraEntity();
    virtual ~RoundCameraEntity() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};
#else
} RoundCameraEntity;
#endif
                                     /* 0x1C0 */

#endif
