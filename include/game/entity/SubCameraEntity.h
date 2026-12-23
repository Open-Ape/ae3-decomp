#ifndef GAME_ENTITY_SUBCAMERAENTITY_H
#define GAME_ENTITY_SUBCAMERAENTITY_H

#include "game/entity.h"

/* What query("Trigger") returns: a switch with its own table. */
struct SubCameraEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 time;
    bool next;              /* preDraw copies it to on */
};

struct SubCameraEntityArea;

/* The layout of std::vector. */
struct SubCameraEntityAreas { SubCameraEntityArea *begin, *end, *limit; };
struct SubCameraEntityNames { simd::Octaword *begin, *end, *limit; };

/* What the object is made from. */
struct SubCameraEntitySettings {
    s32 areaCount, targetCount;
    simd::Octaword name;            /* 0x10 */
    simd::Octaword place;           /* 0x30: name of a transform */
    simd::Octaword texture;         /* 0x50: "tex_name" */
    simd::Octaword areas[4];        /* 0x70: "active_region" */
    simd::Octaword targets[4];      /* 0xF0: "target" */
};

struct SubCameraEntity;

/* What query("subCameraIF") returns. */
struct SubCameraEntityInterface {
    const void *vtable;
    SubCameraEntity *owner;
};

/* A second camera whose picture goes to a texture. It looks at the first of its targets that exists. */
struct SubCameraEntity : Entity {
    void *view;                         /* 0x58: position, target and up of the camera */
    bool on;                            /* 0x5C: touched and trigger.on */
    bool touched;                       /* 0x5D: by the player */
    SubCameraEntityInterface interface; /* 0x60 */
    simd::Octaword textureName;         /* 0x70 */
    s32 texture, width, height;         /* 0x90 */
    simd::Vector defaultTarget;         /* 0xA0: looked at if no target exists */
    SubCameraEntityAreas areas;         /* 0xB0 */
    SubCameraEntityNames targets;       /* 0xBC */
    SubCameraEntityTrigger trigger;     /* 0xC8 */

    SubCameraEntity();
    virtual ~SubCameraEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void update();
};                                      /* 0xE0 */

#endif
