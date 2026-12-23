#ifndef GAME_ENTITY_SCALESENTITY_H
#define GAME_ENTITY_SCALESENTITY_H

#include "game/entity.h"

struct Model;

/* What query("Trigger") returns: a switch with its own table. */
struct ScalesEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 time;
    bool next;              /* preDraw copies it to on */
};

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct ScalesEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What the object is made from. 0x80 bytes. */
struct ScalesEntitySettings {
    simd::Octaword f00;
    simd::Octaword name;            /* 0x20 */
    simd::Octaword place;           /* 0x40: "tag_name", name of its transform */
    simd::Octaword f60;             /* "SCALES_SPLING" */
};

/* A plate on a spring; the player touches it by standing on it. */
struct ScalesEntity : Entity {
    u8 pad58[8];
    ScalesEntitySettings settings;      /* 0x060 */
    ScalesEntityTransform transform;    /* 0x0E0 */
    ScalesEntityTransform original;     /* 0x150: transform at the start */
    void *collision;                    /* 0x1C0, or 0 */
    f32 time;                           /* 0x1C4 */
    simd::Vector world[4];              /* 0x1D0: matrix of the plate */
    bool touched;                       /* 0x210: by the player */
    void *states;                       /* 0x214: state machine */
    ScalesEntityTrigger trigger;        /* 0x218 */
    f32 freeTime;                       /* 0x230: since the player left it */
    simd::Vector movement[4];           /* 0x240: getMatrix("drag"), from the last frame to this one */
    simd::Vector base[4];               /* 0x280: matrix of the plate without the spring */
    f32 height;                         /* 0x2C0: of the plate above transform */
    f32 velocity;                       /* 0x2C4 */
    f32 acceleration;                   /* 0x2C8 */
    f32 targetHeight;                   /* 0x2CC */
    ScalesEntity *owner;                /* 0x2D0: itself */
    Model *model;                       /* 0x2D4 */
    simd::Octaword animationOn;         /* 0x2E0: "sw_scale01_on" */
    simd::Octaword animationOff;        /* 0x300: "sw_scale01_off" */
    f32 animationTime;                  /* 0x320 */

    ScalesEntity();
    virtual ~ScalesEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};                                      /* 0x330 */

#endif
