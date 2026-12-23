#ifndef GAME_ENTITY_BREATHENTITY_H
#define GAME_ENTITY_BREATHENTITY_H

#include "game/entity.h"

/* A switch with its own table. */
struct BreathEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 time;
    bool next;              /* preDraw copies it to on */
};

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct BreathEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What the object is made from. 0x130 bytes. */
struct BreathEntitySettings {
    simd::Octaword f000;
    simd::Octaword name;                /* 0x020 */
    simd::Octaword model;               /* 0x040 */
    simd::Octaword f060;
    simd::Octaword motion;              /* 0x080 */
    simd::Octaword start, middle, end;  /* 0x0A0: names of the transforms */
    simd::Octaword f100;
    void *callback;                     /* 0x120 */
    bool straight;                      /* 0x124: three points on one line instead of the named transforms */
    u8 pad125[0x12C - 0x125];
    f32 rate;                           /* 0x12C: speed of the motion */
};

/* A jet of two segments that hits the player who touches it. 0x480 bytes. */
struct BreathEntity : Entity {
    BreathEntityTrigger trigger;        /* 0x58 */
    BreathEntitySettings settings;      /* 0x70 */
    BreathEntityTransform base;         /* 0x1A0 */
    BreathEntityTransform start;        /* 0x210 */
    BreathEntityTransform middle;       /* 0x280 */
    BreathEntityTransform end;          /* 0x2F0 */
    simd::Vector toMiddle, toEnd;       /* 0x360: from start to middle, from middle to end */
    s32 frames;                         /* 0x380 */
    u8 states[0xC];                     /* 0x384 */
    u8 motion[0x30];                    /* 0x390: moves the object between two transforms */
    simd::Vector modelMatrix[4];        /* 0x3C0 */
    simd::Vector motionMatrix[4];       /* 0x400 */
    void *model;                        /* 0x440 */
    f32 time;                           /* 0x444 */
    void *callback;                     /* 0x448 */
    bool f44C;
    bool touching;                      /* 0x44D: the player was touched in this frame */
    bool wasTouching;                   /* 0x44E */
    bool touchBegins;                   /* 0x44F */
    simd::Vector touchPosition;         /* 0x450 */
    s32 f460;
    f32 f464;
    s32 messages[2];                    /* 0x468: query("MessagePipe") */
    bool moves;                         /* 0x470: messages "kick" and "stop" */
    s32 direction;                      /* 0x474: 0 forward, 1 back */
    f32 motionTime;                     /* 0x478: 0 to 1 */

    BreathEntity();
    virtual ~BreathEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};

#endif
