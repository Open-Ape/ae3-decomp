#ifndef GAME_ENTITY_DROPABLEENTITY_H
#define GAME_ENTITY_DROPABLEENTITY_H

#include "game/entity.h"

struct EntityStateMachine;

/* What query("Trigger") returns: a switch with its own table. */
struct DropableEntityTrigger {
    const void *vtable;
    bool on;                        /* the state of this frame */
    s32 f08, f0C;                   /* both 9 at first */
    f32 time;
    bool next;                      /* preDraw copies it to on */
};

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct DropableEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What the object is made from. 0x150 bytes. */
struct DropableEntitySettings {
    simd::Octaword f000;
    simd::Octaword name;            /* 0x020 */
    simd::Octaword place;           /* 0x040: name of its transform */
    simd::Octaword model;           /* 0x060 */
    simd::Octaword animation;       /* 0x080, or empty */
    u8 pad0A0[0x150 - 0xA0];
};

/* An object below another matrix that a state moves. 0x430 bytes. */
struct DropableEntity : Entity {
    DropableEntityTrigger trigger;  /* 0x058 */
    DropableEntitySettings settings; /* 0x070 */
    simd::Vector base[4];           /* 0x1C0 */
    DropableEntityTransform carried; /* 0x200: below base */
    DropableEntityTransform transform; /* 0x270: of settings.place */
    DropableEntityTransform f2E0;
    DropableEntityTransform local;  /* 0x350: below carried */
    void *model;                    /* 0x3C0 */
    bool touched, hit;              /* 0x3C4 */
    bool plays;                     /* 0x3C6: update moves the animation on */
    simd::Vector drag[4];           /* 0x3D0: the change of the last frame; getMatrix gives it away */
    EntityStateMachine *states;     /* 0x410: VWaitingIdle at first */
    f32 time;                       /* 0x414 */
    bool f418;
    void *visibility;               /* 0x41C */
    s32 messages[2];                /* 0x420: query("MessagePipe") */

    DropableEntity(const DropableEntitySettings &settings);
    virtual ~DropableEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};

#endif
