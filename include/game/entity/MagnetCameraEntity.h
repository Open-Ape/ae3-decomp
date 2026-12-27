#ifndef GAME_ENTITY_MAGNETCAMERAENTITY_H
#define GAME_ENTITY_MAGNETCAMERAENTITY_H

#include "game/entity.h"

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct MagnetCameraEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} MagnetCameraEntityTransform;

/* What the object is made from. 0x90 bytes. */
typedef struct MagnetCameraEntitySettings {
    SimdOctaword f00;
    SimdOctaword name;    /* 0x20: also the one of its camera */
    SimdOctaword plane;   /* 0x40: names of the two transforms */
    SimdOctaword area;    /* 0x60 */
    f32 blendIn;            /* 0x80: time to the camera */
    u8 pad84[0x90 - 0x84];
} MagnetCameraEntitySettings;

/* A camera of the stage that follows the normal one on a plane while the player is in an area.
 * 0x1F0 bytes. */
#ifdef __cplusplus
struct MagnetCameraEntity : Entity {
#else
typedef struct MagnetCameraEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    MagnetCameraEntitySettings settings;    /* 0x60 */
    MagnetCameraEntityTransform plane;      /* 0xF0: the camera stays at y = 0 of it */
    MagnetCameraEntityTransform area;       /* 0x160 */
    b8 touched;                             /* 0x1D0: the player is in the area */
    f32 touchTime;                          /* 0x1D4: counts up while touched */
    void *camera;                           /* 0x1D8 */
    b8 started;                             /* 0x1DC */
    u8 pad1DD[0x1E0 - 0x1DD];
    void *states;                           /* 0x1E0: state machine, VWaitingForTouchState at first */
    u8 pad1E4[0x1F0 - 0x1E4];
#ifdef __cplusplus

    MagnetCameraEntity();
    virtual ~MagnetCameraEntity() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};
#else
} MagnetCameraEntity;
#endif

#endif
