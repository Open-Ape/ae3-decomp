#ifndef GAME_ENTITY_RANGECAMERAENTITY_H
#define GAME_ENTITY_RANGECAMERAENTITY_H

#include "game/entity.h"

struct RangeCameraEntity;

/* What query("Trigger") returns: a switch with its own table. */
struct RangeCameraEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 time;
    bool next;              /* preDraw copies it to on */
};

/* A place in the world: the three vectors and the matrix. */
struct RangeCameraEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* Five places, used only while the part is active. */
struct RangeCameraEntityPart {
    bool active;
    u8 pad001[0xB0 - 0x01];
    RangeCameraEntityTransform places[5];   /* 0x0B0 */
};

/* What the object is made from. 0xEE0 bytes. */
struct RangeCameraEntitySettings {
    simd::Octaword f000;
    simd::Octaword name;            /* 0x020 */
    simd::Octaword f040;
    simd::Octaword range;           /* 0x060: name of the box that turns it on, or empty */
    simd::Octaword cameraPlace;     /* 0x080: name of a transform */
    simd::Octaword targetPlace;     /* 0x0A0: name of a transform, or empty: the middle of the range */
    u8 pad0C0[0xD0 - 0xC0];
    RangeCameraEntityPart parts[4]; /* 0x0D0 */
    u8 padC50[0xEE0 - 0xC50];
};

/* A camera of the stage with a box; it is wanted while the player touches the box. */
struct RangeCameraEntity : Entity {
    u8 pad58[0x60 - 0x58];
    RangeCameraEntitySettings settings; /* 0x060 */
    simd::Vector rangePosition;         /* 0xF40 */
    simd::Vector rangeRotation;         /* 0xF50: quaternion */
    simd::Vector rangeSize;             /* 0xF60 */
    bool wanted;                        /* 0xF70: a touch or a message sets it */
    RangeCameraEntityTrigger trigger;   /* 0xF74 */
    void *states;                       /* 0xF8C: state machine, runs while hasParts is not set */
    RangeCameraEntityTransform cameraTransform; /* 0xF90 */
    void *camera;                       /* 0x1000 */
    void *target;                       /* 0x1004: what the camera looks at */
    RangeCameraEntityTransform targetTransform; /* 0x1010 */
    simd::Vector playerPosition;        /* 0x1080: at first */
    simd::Vector f1090;
    bool hasParts;                      /* 0x10A0: it uses settings.parts and partStates */
    f32 time;                           /* 0x10A4 */
    void *partStates;                   /* 0x10A8: state machine, runs while hasParts is set */
    s32 *touchesBegin, *touchesEnd, *touchesLimit;  /* 0x10AC: shapes that the player touches */
    s32 *leavesBegin, *leavesEnd, *leavesLimit;     /* 0x10B8: the same for shape 99 */
    s32 *othersBegin, *othersEnd, *othersLimit;     /* 0x10C4: shapes 80 to 89, touched by other objects */
    bool playerKnown;                   /* 0x10D0: playerPosition is set */
    s32 messages[2];                    /* 0x10D4: query("MessagePipe"), it takes "touchin" and "touchout" */
    bool enabled;                       /* 0x10DC: touches count */
    bool forced;                        /* 0x10DD: the state that the last message asked for */
    bool byMessage;                     /* 0x10DE: a message decides, not the touches */
    const void *f10E0;                  /* table of another part: query("QueryComment") */
    RangeCameraEntity *owner;           /* 0x10E4 */
    void *f10E8;
    s32 f10EC;
    simd::Vector f10F0;

    RangeCameraEntity();
    virtual ~RangeCameraEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};

#endif
