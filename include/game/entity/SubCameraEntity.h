#ifndef GAME_ENTITY_SUBCAMERAENTITY_H
#define GAME_ENTITY_SUBCAMERAENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

struct SubCameraEntityArea;

/* The layout of std::vector. */
typedef struct SubCameraEntityAreas { struct SubCameraEntityArea *begin, *end, *limit; } SubCameraEntityAreas;
typedef struct SubCameraEntityNames { SimdOctaword *begin, *end, *limit; } SubCameraEntityNames;

/* What the object is made from. */
typedef struct SubCameraEntitySettings {
    s32 areaCount, targetCount;
    SimdOctaword name;            /* 0x10 */
    SimdOctaword place;           /* 0x30: name of a transform */
    SimdOctaword texture;         /* 0x50: "tex_name" */
    SimdOctaword areas[4];        /* 0x70: "active_region" */
    SimdOctaword targets[4];      /* 0xF0: "target" */
} SubCameraEntitySettings;

struct SubCameraEntity;

/* What query("subCameraIF") returns. */
typedef struct SubCameraEntityInterface {
    const void *vtable;
    struct SubCameraEntity *owner;
} SubCameraEntityInterface;

/* A second camera whose picture goes to a texture. It looks at the first of its targets that exists. */
#ifdef __cplusplus
struct SubCameraEntity : Entity {
#else
typedef struct SubCameraEntity {
    ENTITY_FIELDS
#endif
    void *view;                         /* 0x58: position, target and up of the camera */
    b8 on;                              /* 0x5C: touched and trigger.on */
    b8 touched;                         /* 0x5D: by the player */
    SubCameraEntityInterface interface; /* 0x60 */
    u8 pad68[0x70 - 0x68];
    SimdOctaword textureName;           /* 0x70 */
    s32 texture, width, height;         /* 0x90 */
    u8 pad9C[0xA0 - 0x9C];
    SimdVector defaultTarget;           /* 0xA0: looked at if no target exists */
    SubCameraEntityAreas areas;         /* 0xB0 */
    SubCameraEntityNames targets;       /* 0xBC */
#ifdef __cplusplus
    TriggerPart trigger;                /* 0xC8 */
#else
    u8 trigger[0x18];
#endif
#ifdef __cplusplus

    SubCameraEntity();
    virtual ~SubCameraEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void update();
};
#else
} SubCameraEntity;
#endif
                                     /* 0xE0 */

#endif
