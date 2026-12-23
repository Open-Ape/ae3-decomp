#ifndef GAME_ENTITY_GUIDEENTITY_H
#define GAME_ENTITY_GUIDEENTITY_H

#include "game/entity.h"

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct GuideEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What the object is made from. 0x40 bytes. */
struct GuideEntitySettings {
    simd::Octaword name;
    simd::Octaword place;   /* 0x20: name of its transform */
};

/* A sign of the user interface at a place of the stage; it fades at the sides of the screen. 0x120 bytes. */
struct GuideEntity : Entity {
    u8 pad58[0x60 - 0x58];
    GuideEntitySettings settings;       /* 0x60 */
    GuideEntityTransform transform;     /* 0xA0 */
    void **sign;                        /* 0x110: "uis_name" of the configuration */
    f32 time;                           /* 0x114 */
    bool f118;                          /* preDraw calls func_003773C8 while it is set */

    GuideEntity();
    virtual ~GuideEntity() throw();
    virtual void preDraw();
    virtual void update();
};

#endif
