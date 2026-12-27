#ifndef GAME_ENTITY_TIEENTITY_H
#define GAME_ENTITY_TIEENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

struct Model;

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct TieEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} TieEntityTransform;

#ifdef __cplusplus
/* The last hits, to count each blow once (boss_HitHistory_isNew). */
struct TieEntityHits {
    Hit entries[8];
    s32 next;
};
#endif

/* What the object is made from. 0xC0 bytes. The names of script_new_ent_Tie are in quotes. */
typedef struct TieEntitySettings {
    SimdOctaword f00;
    SimdOctaword name;            /* 0x20 */
    SimdOctaword place;           /* 0x40: "tag_name", name of its transform */
    SimdOctaword model;           /* 0x60 */
    s32 jointCount;                 /* 0x80: "n_joint" */
    SimdOctaword jointName;       /* 0x90: "joint_name", the bones have a number behind it */
    f32 jointLength;                /* 0xB0: "len_joint" */
    f32 gravity;                    /* 0xB4 */
} TieEntitySettings;

struct TieEntityJoint;

/* The layout of std::vector. */
typedef struct TieEntityJoints { struct TieEntityJoint **begin, **end, **limit; } TieEntityJoints;

/* A chain of joints that hangs from its place and swings when it is hit. */
#ifdef __cplusplus
struct TieEntity : Entity {
#else
typedef struct TieEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    TieEntitySettings settings;         /* 0x060 */
    struct Model *model;                       /* 0x120 */
    u8 pad124[0x130 - 0x124];
    TieEntityTransform transform;       /* 0x130 */
    f32 time;                           /* 0x1A0 */
    TieEntityJoints joints;             /* 0x1A4 */
    f32 hitTime;                        /* 0x1B0: since the last hit */
#ifdef __cplusplus
    TriggerPart trigger;                /* 0x1B4 */
#else
    u8 trigger[0x18];
#endif
    s32 messages[2];                    /* 0x1CC: query("MessagePipe") */
    s32 bones[64];                      /* 0x1D4: number of the bone of each joint, or -1 */
    b8 hasSensor;                       /* 0x2D4: "tag_sensor" */
    u8 pad2D5[0x2E0 - 0x2D5];
    SimdVector sensor;                  /* 0x2E0: the place of the sensor */
    f32 sensorTime;                     /* 0x2F0: since the last hit */
    f32 forceRatio;                     /* 0x2F4 */
    u8 pad2F8[0x300 - 0x2F8];
#ifdef __cplusplus
    TieEntityHits hits;                 /* 0x300 */
#else
    u8 hits[0x290];
#endif
#ifdef __cplusplus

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
};
#else
} TieEntity;
#endif
                                     /* 0x590 */

#endif
