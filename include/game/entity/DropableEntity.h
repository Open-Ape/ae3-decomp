#ifndef GAME_ENTITY_DROPABLEENTITY_H
#define GAME_ENTITY_DROPABLEENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

struct EntityStateMachine;

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct DropableEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} DropableEntityTransform;

/* What the object is made from. 0x150 bytes. */
typedef struct DropableEntitySettings {
    SimdOctaword f000;
    SimdOctaword name;            /* 0x020 */
    SimdOctaword place;           /* 0x040: name of its transform */
    SimdOctaword model;           /* 0x060 */
    SimdOctaword animation;       /* 0x080, or empty */
    u8 pad0A0[0x150 - 0xA0];
} DropableEntitySettings;

/* An object below another matrix that a state moves. 0x430 bytes. */
#ifdef __cplusplus
struct DropableEntity : Entity {
#else
typedef struct DropableEntity {
    ENTITY_FIELDS
#endif
#ifdef __cplusplus
    TriggerPart trigger;            /* 0x058 */
#else
    u8 trigger[0x18];
#endif
    DropableEntitySettings settings; /* 0x070 */
    SimdVector base[4];             /* 0x1C0 */
    DropableEntityTransform carried; /* 0x200: below base */
    DropableEntityTransform transform; /* 0x270: of settings.place */
    DropableEntityTransform f2E0;
    DropableEntityTransform local;  /* 0x350: below carried */
    void *model;                    /* 0x3C0 */
    b8 touched, hit;                /* 0x3C4 */
    b8 plays;                       /* 0x3C6: update moves the animation on */
    u8 pad3C7[0x3D0 - 0x3C7];
    SimdVector drag[4];             /* 0x3D0: the change of the last frame; getMatrix gives it away */
    struct EntityStateMachine *states;     /* 0x410: VWaitingIdle at first */
    f32 time;                       /* 0x414 */
    b8 f418;
    void *visibility;               /* 0x41C */
    s32 messages[2];                /* 0x420: query("MessagePipe") */
    u8 pad428[0x430 - 0x428];
#ifdef __cplusplus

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
#else
} DropableEntity;
#endif

#endif
