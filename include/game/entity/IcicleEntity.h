#ifndef GAME_ENTITY_ICICLEENTITY_H
#define GAME_ENTITY_ICICLEENTITY_H

#include "game/entity.h"

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct IcicleEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What query("Trigger") returns: a switch with its own table. */
struct IcicleEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 value;              /* 0 at first; FogHandlerEntity_update blends by it */
    bool next;              /* preDraw copies it to on */
};

/* What the object is made from. 0xB0 bytes. */
struct IcicleEntitySettings {
    simd::Octaword f00;
    simd::Octaword name;    /* 0x20 */
    simd::Octaword place;   /* 0x40: name of its transform */
    simd::Octaword model;   /* 0x60 */
    f32 f80;
    f32 fallSpeed;          /* 0x84: how fast fallTime goes */
    f32 scale;              /* 0x88: of the model */
    u8 pad8C[0xB0 - 0x8C];
};

/* An icicle that falls and breaks. 0x1D0 bytes. */
struct IcicleEntity : Entity {
    u8 pad58[0x60 - 0x58];
    IcicleEntitySettings settings;      /* 0x60 */
    void *states;                       /* 0x110: state machine, PrepareState at first */
    IcicleEntityTransform transform;    /* 0x120 */
    f32 velocity;                       /* 0x190: of y, per second; 0 while it does not fall */
    f32 time;                           /* 0x194 */
    bool falling;                       /* 0x198: set by DropState */
    f32 fallTime;                       /* 0x19C: grows by settings.fallSpeed per second */
    void *model;                        /* 0x1A0 */
    f32 scale;                          /* 0x1A4 */
    s32 messages[2];                    /* 0x1A8: query("MessagePipe") */
    f32 hitTime;                        /* 0x1B0: since the last hit */
    bool hit;                           /* 0x1B4: since the last preDraw */
    IcicleEntityTrigger trigger;        /* 0x1B8 */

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

#endif
