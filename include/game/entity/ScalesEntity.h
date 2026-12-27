#ifndef GAME_ENTITY_SCALESENTITY_H
#define GAME_ENTITY_SCALESENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

struct Model;

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct ScalesEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} ScalesEntityTransform;

/* What the object is made from. 0x80 bytes. */
typedef struct ScalesEntitySettings {
    SimdOctaword f00;
    SimdOctaword name;            /* 0x20 */
    SimdOctaword place;           /* 0x40: "tag_name", name of its transform */
    SimdOctaword f60;             /* "SCALES_SPLING" */
} ScalesEntitySettings;

/* A plate on a spring; the player touches it by standing on it. */
#ifdef __cplusplus
struct ScalesEntity : Entity {
#else
typedef struct ScalesEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    ScalesEntitySettings settings;      /* 0x060 */
    ScalesEntityTransform transform;    /* 0x0E0 */
    ScalesEntityTransform original;     /* 0x150: transform at the start */
    void *collision;                    /* 0x1C0, or 0 */
    f32 time;                           /* 0x1C4 */
    u8 pad1C8[0x1D0 - 0x1C8];
    SimdVector world[4];                /* 0x1D0: matrix of the plate */
    b8 touched;                         /* 0x210: by the player */
    void *states;                       /* 0x214: state machine */
#ifdef __cplusplus
    TriggerPart trigger;                /* 0x218 */
#else
    u8 trigger[0x18];
#endif
    f32 freeTime;                       /* 0x230: since the player left it */
    u8 pad234[0x240 - 0x234];
    SimdVector movement[4];             /* 0x240: getMatrix("drag"), from the last frame to this one */
    SimdVector base[4];                 /* 0x280: matrix of the plate without the spring */
    f32 height;                         /* 0x2C0: of the plate above transform */
    f32 velocity;                       /* 0x2C4 */
    f32 acceleration;                   /* 0x2C8 */
    f32 targetHeight;                   /* 0x2CC */
    struct ScalesEntity *owner;                /* 0x2D0: itself */
    struct Model *model;                       /* 0x2D4 */
    u8 pad2D8[0x2E0 - 0x2D8];
    SimdOctaword animationOn;           /* 0x2E0: "sw_scale01_on" */
    SimdOctaword animationOff;          /* 0x300: "sw_scale01_off" */
    f32 animationTime;                  /* 0x320 */
    u8 pad324[0x330 - 0x324];
#ifdef __cplusplus

    ScalesEntity();
    virtual ~ScalesEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};
#else
} ScalesEntity;
#endif
                                     /* 0x330 */

#endif
