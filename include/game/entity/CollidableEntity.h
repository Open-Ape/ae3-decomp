#ifndef GAME_ENTITY_COLLIDABLEENTITY_H
#define GAME_ENTITY_COLLIDABLEENTITY_H

#include "game/entity.h"

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct CollidableEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} CollidableEntityTransform;

/* What the object is made from: the settings of new_ent("Collidable", ...). 0x140 bytes. */
typedef struct CollidableEntitySettings {
    CollidableEntityTransform transform;
    SimdOctaword name;            /* 0x070 */
    SimdOctaword model;           /* 0x090 */
    SimdOctaword place;           /* 0x0B0: name of its transform, or empty */
    SimdOctaword animation;       /* 0x0D0: "anim_name", or empty */
    SimdVector startPosition, startRotation; /* 0x0F0 */
    void *listener;                 /* 0x110: moves it, or 0 */
    SimdOctaword bone;            /* 0x120: "primary_node_name", the bone that carries it, or empty */
} CollidableEntitySettings;

/* What the listener gets. */
typedef struct CollidableEntityEvent {
    SimdVector position, rotation;
    void *model;
} CollidableEntityEvent;

/* A model of the stage that can be touched. 0x280 bytes. */
#ifdef __cplusplus
struct CollidableEntity : Entity {
#else
typedef struct CollidableEntity {
    ENTITY_FIELDS
#endif
    f32 time;                       /* 0x058 */
    u8 pad5C[0x60 - 0x5C];
    CollidableEntitySettings settings; /* 0x060 */
    void *model;                    /* 0x1A0 */
    u8 pad1A4[0x1B0 - 0x1A4];
    CollidableEntityEvent event;    /* 0x1B0 */
    SimdVector drag[4];             /* 0x1E0: the change of world since the last frame; getMatrix("drag") */
    SimdVector world[4];            /* 0x220 */
    s32 frames;                     /* 0x260 */
    s32 messages[2];                /* 0x264: query("MessagePipe") */
    b8 collides;                    /* 0x26C: messages "col_on" and "col_off" */
    void *soundHolder;              /* 0x270: query("SeEntHolder") makes it, or 0 */
    u8 pad274[0x280 - 0x274];
#ifdef __cplusplus

    CollidableEntity(const CollidableEntitySettings &settings);
    virtual ~CollidableEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};
#else
} CollidableEntity;
#endif

#endif
