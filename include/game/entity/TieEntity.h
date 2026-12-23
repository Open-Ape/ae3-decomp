#ifndef GAME_ENTITY_TIEENTITY_H
#define GAME_ENTITY_TIEENTITY_H

#include "game/entity.h"

struct Model;

/* What query("Trigger") returns: a switch with its own table. */
struct TieEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 time;
    bool next;              /* preDraw copies it to on */
};

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct TieEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* The last hits, to count each blow once (func_0044BE58). */
struct TieEntityHits {
    Hit entries[8];
    s32 next;
};

/* What the object is made from. 0xC0 bytes. The names of script_new_ent_Tie are in quotes. */
struct TieEntitySettings {
    simd::Octaword f00;
    simd::Octaword name;            /* 0x20 */
    simd::Octaword place;           /* 0x40: "tag_name", name of its transform */
    simd::Octaword model;           /* 0x60 */
    s32 jointCount;                 /* 0x80: "n_joint" */
    simd::Octaword jointName;       /* 0x90: "joint_name", the bones have a number behind it */
    f32 jointLength;                /* 0xB0: "len_joint" */
    f32 gravity;                    /* 0xB4 */
};

struct TieEntityJoint;

/* The layout of std::vector. */
struct TieEntityJoints { TieEntityJoint **begin, **end, **limit; };

/* A chain of joints that hangs from its place and swings when it is hit. */
struct TieEntity : Entity {
    u8 pad58[8];
    TieEntitySettings settings;         /* 0x060 */
    Model *model;                       /* 0x120 */
    TieEntityTransform transform;       /* 0x130 */
    f32 time;                           /* 0x1A0 */
    TieEntityJoints joints;             /* 0x1A4 */
    f32 hitTime;                        /* 0x1B0: since the last hit */
    TieEntityTrigger trigger;           /* 0x1B4 */
    s32 messages[2];                    /* 0x1CC: query("MessagePipe") */
    s32 bones[64];                      /* 0x1D4: number of the bone of each joint, or -1 */
    bool hasSensor;                     /* 0x2D4: "tag_sensor" */
    simd::Vector sensor;                /* 0x2E0: the place of the sensor */
    f32 sensorTime;                     /* 0x2F0: since the last hit */
    f32 forceRatio;                     /* 0x2F4 */
    TieEntityHits hits;                 /* 0x300 */

    TieEntity();
    virtual ~TieEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};                                      /* 0x590 */

#endif
