#ifndef GAME_ENTITY_GUIDEENTITY_H
#define GAME_ENTITY_GUIDEENTITY_H

#include "game/entity.h"

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct GuideEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} GuideEntityTransform;

/* What the object is made from. 0x40 bytes. */
typedef struct GuideEntitySettings {
    SimdOctaword name;
    SimdOctaword place;   /* 0x20: name of its transform */
} GuideEntitySettings;

/* A sign of the user interface at a place of the stage; it fades at the sides of the screen. 0x120 bytes. */
#ifdef __cplusplus
struct GuideEntity : Entity {
#else
typedef struct GuideEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    GuideEntitySettings settings;       /* 0x60 */
    GuideEntityTransform transform;     /* 0xA0 */
    void **sign;                        /* 0x110: "uis_name" of the configuration */
    f32 time;                           /* 0x114 */
    b8 f118;                            /* preDraw calls guide_updateOpacity while it is set */
    u8 pad119[0x120 - 0x119];
#ifdef __cplusplus

    GuideEntity();
    virtual ~GuideEntity() throw();
    virtual void preDraw();
    virtual void update();
};
#else
} GuideEntity;
#endif

#endif
