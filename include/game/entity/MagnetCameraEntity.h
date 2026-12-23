#ifndef GAME_ENTITY_MAGNETCAMERAENTITY_H
#define GAME_ENTITY_MAGNETCAMERAENTITY_H

#include "game/entity.h"

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct MagnetCameraEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What the object is made from. 0x90 bytes. */
struct MagnetCameraEntitySettings {
    simd::Octaword f00;
    simd::Octaword name;    /* 0x20: also the one of its camera */
    simd::Octaword plane;   /* 0x40: names of the two transforms */
    simd::Octaword area;    /* 0x60 */
    f32 blendIn;            /* 0x80: time to the camera */
    u8 pad84[0x90 - 0x84];
};

/* A camera of the stage that follows the normal one on a plane while the player is in an area.
 * 0x1F0 bytes. */
struct MagnetCameraEntity : Entity {
    u8 pad58[0x60 - 0x58];
    MagnetCameraEntitySettings settings;    /* 0x60 */
    MagnetCameraEntityTransform plane;      /* 0xF0: the camera stays at y = 0 of it */
    MagnetCameraEntityTransform area;       /* 0x160 */
    bool touched;                           /* 0x1D0: the player is in the area */
    f32 touchTime;                          /* 0x1D4: counts up while touched */
    void *camera;                           /* 0x1D8 */
    bool started;                           /* 0x1DC */
    void *states;                           /* 0x1E0: state machine, VWaitingForTouchState at first */

    MagnetCameraEntity();
    virtual ~MagnetCameraEntity() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};

#endif
