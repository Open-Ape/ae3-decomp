#ifndef GAME_ENTITY_RANGECAMERAENTITY_H
#define GAME_ENTITY_RANGECAMERAENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

struct RangeCameraEntity;

/* A place in the world: the three vectors and the matrix. */
typedef struct RangeCameraEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} RangeCameraEntityTransform;

/* Five places, used only while the part is active. */
typedef struct RangeCameraEntityPart {
    b8 active;
    u8 pad001[0xB0 - 0x01];
    RangeCameraEntityTransform places[5];   /* 0x0B0 */
} RangeCameraEntityPart;

/* What the object is made from. 0xEE0 bytes. */
typedef struct RangeCameraEntitySettings {
    SimdOctaword f000;
    SimdOctaword name;            /* 0x020 */
    SimdOctaword f040;
    SimdOctaword range;           /* 0x060: name of the box that turns it on, or empty */
    SimdOctaword cameraPlace;     /* 0x080: name of a transform */
    SimdOctaword targetPlace;     /* 0x0A0: name of a transform, or empty: the middle of the range */
    u8 pad0C0[0xD0 - 0xC0];
    RangeCameraEntityPart parts[4]; /* 0x0D0 */
    u8 padC50[0xEE0 - 0xC50];
} RangeCameraEntitySettings;

/* A camera of the stage with a box; it is wanted while the player touches the box. */
#ifdef __cplusplus
struct RangeCameraEntity : Entity {
#else
typedef struct RangeCameraEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    RangeCameraEntitySettings settings; /* 0x060 */
    SimdVector rangePosition;           /* 0xF40 */
    SimdVector rangeRotation;           /* 0xF50: quaternion */
    SimdVector rangeSize;               /* 0xF60 */
    b8 wanted;                          /* 0xF70: a touch or a message sets it */
#ifdef __cplusplus
    TriggerPart trigger;                /* 0xF74 */
#else
    u8 trigger[0x18];
#endif
    void *states;                       /* 0xF8C: state machine, runs while hasParts is not set */
    RangeCameraEntityTransform cameraTransform; /* 0xF90 */
    void *camera;                       /* 0x1000 */
    void *target;                       /* 0x1004: what the camera looks at */
    u8 pad1008[0x1010 - 0x1008];
    RangeCameraEntityTransform targetTransform; /* 0x1010 */
    SimdVector playerPosition;          /* 0x1080: at first */
    SimdVector f1090;
    b8 hasParts;                        /* 0x10A0: it uses settings.parts and partStates */
    f32 time;                           /* 0x10A4 */
    void *partStates;                   /* 0x10A8: state machine, runs while hasParts is set */
    s32 *touchesBegin, *touchesEnd, *touchesLimit;  /* 0x10AC: shapes that the player touches */
    s32 *leavesBegin, *leavesEnd, *leavesLimit;     /* 0x10B8: the same for shape 99 */
    s32 *othersBegin, *othersEnd, *othersLimit;     /* 0x10C4: shapes 80 to 89, touched by other objects */
    b8 playerKnown;                     /* 0x10D0: playerPosition is set */
    s32 messages[2];                    /* 0x10D4: query("MessagePipe"), it takes "touchin" and "touchout" */
    b8 enabled;                         /* 0x10DC: touches count */
    b8 forced;                          /* 0x10DD: the state that the last message asked for */
    b8 byMessage;                       /* 0x10DE: a message decides, not the touches */
    u8 pad10DF[0x10E0 - 0x10DF];
    const void *f10E0;                  /* table of another part: query("QueryComment") */
    struct RangeCameraEntity *owner;           /* 0x10E4 */
    void *f10E8;
    s32 f10EC;
    SimdVector f10F0;
#ifdef __cplusplus

    RangeCameraEntity();
    virtual ~RangeCameraEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};
#else
} RangeCameraEntity;
#endif

#endif
