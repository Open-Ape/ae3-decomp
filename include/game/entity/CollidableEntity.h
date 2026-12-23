#ifndef GAME_ENTITY_COLLIDABLEENTITY_H
#define GAME_ENTITY_COLLIDABLEENTITY_H

#include "game/entity.h"

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct CollidableEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What the object is made from: the settings of new_ent("Collidable", ...). 0x140 bytes. */
struct CollidableEntitySettings {
    CollidableEntityTransform transform;
    simd::Octaword name;            /* 0x070 */
    simd::Octaword model;           /* 0x090 */
    simd::Octaword place;           /* 0x0B0: name of its transform, or empty */
    simd::Octaword animation;       /* 0x0D0: "anim_name", or empty */
    simd::Vector startPosition, startRotation; /* 0x0F0 */
    void *listener;                 /* 0x110: moves it, or 0 */
    simd::Octaword bone;            /* 0x120: "primary_node_name", the bone that carries it, or empty */
};

/* What the listener gets. */
struct CollidableEntityEvent {
    simd::Vector position, rotation;
    void *model;
};

/* A model of the stage that can be touched. 0x280 bytes. */
struct CollidableEntity : Entity {
    f32 time;                       /* 0x058 */
    CollidableEntitySettings settings; /* 0x060 */
    void *model;                    /* 0x1A0 */
    CollidableEntityEvent event;    /* 0x1B0 */
    simd::Vector drag[4];           /* 0x1E0: the change of world since the last frame; getMatrix("drag") */
    simd::Vector world[4];          /* 0x220 */
    s32 frames;                     /* 0x260 */
    s32 messages[2];                /* 0x264: query("MessagePipe") */
    bool collides;                  /* 0x26C: messages "col_on" and "col_off" */
    void *soundHolder;              /* 0x270: query("SeEntHolder") makes it, or 0 */

    CollidableEntity(const CollidableEntitySettings &settings);
    virtual ~CollidableEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};

#endif
