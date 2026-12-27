#ifndef GAME_ENTITY_DEBUGENTITY_H
#define GAME_ENTITY_DEBUGENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct DebugEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} DebugEntityTransform;

/* What the object is made from. 0xA0 bytes. */
typedef struct DebugEntitySettings {
    SimdOctaword name;
    SimdOctaword type;            /* 0x20: "dbgtype": "parts", "sarubook", ... */
    SimdOctaword place;           /* 0x40: name of its transform */
    SimdOctaword model;           /* 0x60 */
    SimdOctaword animation;       /* 0x80, or empty */
} DebugEntitySettings;

/* Shows a model for tests. 0x1A0 bytes. */
#ifdef __cplusplus
struct DebugEntity : Entity {
#else
typedef struct DebugEntity {
    ENTITY_FIELDS
#endif
#ifdef __cplusplus
    TriggerPart trigger;            /* 0x058 */
#else
    u8 trigger[0x18];
#endif
    DebugEntitySettings settings;   /* 0x070 */
    DebugEntityTransform transform; /* 0x110 */
    void *model;                    /* 0x180 */
    b8 touched, hit;                /* 0x184 */
    b8 plays;                       /* 0x186: update moves the animation on */
    b8 f187;
    f32 angle;                      /* 0x188 */
    s32 texture;                    /* 0x18C: only for "sarubook" */
    s32 f190, f194, f198;
    u8 pad19C[0x1A0 - 0x19C];
#ifdef __cplusplus

    DebugEntity(const DebugEntitySettings &settings);
    virtual ~DebugEntity() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};
#else
} DebugEntity;
#endif

#endif
