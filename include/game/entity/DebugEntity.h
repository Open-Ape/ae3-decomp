#ifndef GAME_ENTITY_DEBUGENTITY_H
#define GAME_ENTITY_DEBUGENTITY_H

#include "game/entity.h"

/* What query("Trigger") returns: a switch with its own table. */
struct DebugEntityTrigger {
    const void *vtable;
    bool on;                        /* the state of this frame */
    s32 f08, f0C;                   /* both 9 at first */
    f32 time;
    bool next;                      /* preDraw copies it to on */
};

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct DebugEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What the object is made from. 0xA0 bytes. */
struct DebugEntitySettings {
    simd::Octaword name;
    simd::Octaword type;            /* 0x20: "dbgtype": "parts", "sarubook", ... */
    simd::Octaword place;           /* 0x40: name of its transform */
    simd::Octaword model;           /* 0x60 */
    simd::Octaword animation;       /* 0x80, or empty */
};

/* Shows a model for tests. 0x1A0 bytes. */
struct DebugEntity : Entity {
    DebugEntityTrigger trigger;     /* 0x058 */
    DebugEntitySettings settings;   /* 0x070 */
    DebugEntityTransform transform; /* 0x110 */
    void *model;                    /* 0x180 */
    bool touched, hit;              /* 0x184 */
    bool plays;                     /* 0x186: update moves the animation on */
    bool f187;
    f32 angle;                      /* 0x188 */
    s32 texture;                    /* 0x18C: only for "sarubook" */
    s32 f190, f194, f198;

    DebugEntity(const DebugEntitySettings &settings);
    virtual ~DebugEntity() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};

#endif
