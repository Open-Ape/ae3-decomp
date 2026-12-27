#ifndef GAME_ENTITY_ICICLEENTITY_H
#define GAME_ENTITY_ICICLEENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct IcicleEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} IcicleEntityTransform;

/* What the object is made from. 0xB0 bytes. */
typedef struct IcicleEntitySettings {
    SimdOctaword f00;
    SimdOctaword name;    /* 0x20 */
    SimdOctaword place;   /* 0x40: name of its transform */
    SimdOctaword model;   /* 0x60 */
    f32 f80;
    f32 fallSpeed;          /* 0x84: how fast fallTime goes */
    f32 scale;              /* 0x88: of the model */
    u8 pad8C[0xB0 - 0x8C];
} IcicleEntitySettings;

/* An icicle that falls and breaks. 0x1D0 bytes. */
#ifdef __cplusplus
struct IcicleEntity : Entity {
#else
typedef struct IcicleEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    IcicleEntitySettings settings;      /* 0x60 */
    void *states;                       /* 0x110: state machine, PrepareState at first */
    u8 pad114[0x120 - 0x114];
    IcicleEntityTransform transform;    /* 0x120 */
    f32 velocity;                       /* 0x190: of y, per second; 0 while it does not fall */
    f32 time;                           /* 0x194 */
    b8 falling;                         /* 0x198: set by DropState */
    f32 fallTime;                       /* 0x19C: grows by settings.fallSpeed per second */
    void *model;                        /* 0x1A0 */
    f32 scale;                          /* 0x1A4 */
    s32 messages[2];                    /* 0x1A8: query("MessagePipe") */
    f32 hitTime;                        /* 0x1B0: since the last hit */
    b8 hit;                             /* 0x1B4: since the last preDraw */
#ifdef __cplusplus
    TriggerPart trigger;                /* 0x1B8 */
#else
    u8 trigger[0x18];
#endif
#ifdef __cplusplus

    IcicleEntity();
    virtual ~IcicleEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};
#else
} IcicleEntity;
#endif

#endif
