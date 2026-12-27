#ifndef GAME_ENTITY_BREATHENTITY_H
#define GAME_ENTITY_BREATHENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct BreathEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} BreathEntityTransform;

/* What the object is made from. 0x130 bytes. */
typedef struct BreathEntitySettings {
    SimdOctaword f000;
    SimdOctaword name;                /* 0x020 */
    SimdOctaword model;               /* 0x040 */
    SimdOctaword f060;
    SimdOctaword motion;              /* 0x080 */
    SimdOctaword start, middle, end;  /* 0x0A0: names of the transforms */
    SimdOctaword f100;
    void *callback;                     /* 0x120 */
    b8 straight;                      /* 0x124: three points on one line instead of the named transforms */
    u8 pad125[0x12C - 0x125];
    f32 rate;                           /* 0x12C: speed of the motion */
} BreathEntitySettings;

/* A jet of two segments that hits the player who touches it. 0x480 bytes. */
#ifdef __cplusplus
struct BreathEntity : Entity {
#else
typedef struct BreathEntity {
    ENTITY_FIELDS
#endif
#ifdef __cplusplus
    TriggerPart trigger;                /* 0x58 */
#else
    u8 trigger[0x18];
#endif
    BreathEntitySettings settings;      /* 0x70 */
    BreathEntityTransform base;         /* 0x1A0 */
    BreathEntityTransform start;        /* 0x210 */
    BreathEntityTransform middle;       /* 0x280 */
    BreathEntityTransform end;          /* 0x2F0 */
    SimdVector toMiddle, toEnd;         /* 0x360: from start to middle, from middle to end */
    s32 frames;                         /* 0x380 */
    u8 states[0xC];                     /* 0x384 */
    u8 motion[0x30];                    /* 0x390: moves the object between two transforms */
    SimdVector modelMatrix[4];          /* 0x3C0 */
    SimdVector motionMatrix[4];         /* 0x400 */
    void *model;                        /* 0x440 */
    f32 time;                           /* 0x444 */
    void *callback;                     /* 0x448 */
    b8 f44C;
    b8 touching;                        /* 0x44D: the player was touched in this frame */
    b8 wasTouching;                     /* 0x44E */
    b8 touchBegins;                     /* 0x44F */
    SimdVector touchPosition;           /* 0x450 */
    s32 f460;
    f32 f464;
    s32 messages[2];                    /* 0x468: query("MessagePipe") */
    b8 moves;                           /* 0x470: messages "kick" and "stop" */
    s32 direction;                      /* 0x474: 0 forward, 1 back */
    f32 motionTime;                     /* 0x478: 0 to 1 */
    u8 pad47C[0x480 - 0x47C];
#ifdef __cplusplus

    BreathEntity();
    virtual ~BreathEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};
#else
} BreathEntity;
#endif

#endif
