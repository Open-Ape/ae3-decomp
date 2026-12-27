#ifndef GAME_ENTITY_ROPEENTITY_H
#define GAME_ENTITY_ROPEENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* The virtual table is in the data of the game. */
#pragma interface

struct Model;

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct RopeEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} RopeEntityTransform;

/* What the object is made from. 0x120 bytes. The names of script_new_ent_Rope are in quotes. */
typedef struct RopeEntitySettings {
    SimdOctaword f000;
    SimdOctaword name;            /* 0x020 */
    SimdOctaword start, end;      /* 0x040: "tag_start", "tag_end": transforms it hangs between */
    SimdOctaword model;           /* 0x080: hangs at its end, or empty */
    f32 velocityFriction;           /* 0x0A0 */
    f32 springConstant;             /* 0x0A4 */
    b8 runtime;                   /* 0x0A8: "flg_runtime", takes the two points below instead of start and end */
    SimdVector startPoint, endPoint; /* 0x0B0 */
    f32 throwingTime;               /* 0x0D0 */
    SimdOctaword target;          /* 0x0E0: "target_kite", the object it is locked to, or empty */
    b8 kickAtOnce;                /* 0x100: "imm_kick" */
    f32 f104, f108;
    f32 centerDown;                 /* 0x10C */
    f32 roll;                       /* 0x110: "adj_z_rot" */
    b8 idle;                      /* 0x114: "b_idle" */
    b8 forceDraw;                 /* 0x115 */
} RopeEntitySettings;

struct RopeEntitySegment;
struct RopeEntityPoint;

/* The layout of std::vector. */
typedef struct RopeEntitySegments { struct RopeEntitySegment **begin, **end, **limit; } RopeEntitySegments;
typedef struct RopeEntityPoints { struct RopeEntityPoint **begin, **end, **limit; } RopeEntityPoints;

/* What query("iPosture") returns: the transforms of this and the last frame. */
typedef struct RopeEntityPosture {
    const void *vtable;
    RopeEntityTransform last, next; /* preDraw copies next to last */
} RopeEntityPosture;

/* A rope between two points, made of segments. */
#ifdef __cplusplus
struct RopeEntity : Entity {
#else
typedef struct RopeEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    RopeEntitySettings settings;        /* 0x060 */
    RopeEntityTransform start, end;     /* 0x180 */
    RopeEntitySegments segments;        /* 0x260 */
    RopeEntityPoints points;            /* 0x26C */
    f32 step;                           /* 0x278: length of a segment */
    f32 length;                         /* 0x27C */
    void *states;                       /* 0x280: state machine */
#ifdef __cplusplus
    TriggerPart trigger;                /* 0x284 */
#else
    u8 trigger[0x18];
#endif
    struct RopeEntity *owner;                  /* 0x29C: itself */
    SimdVector playerMatrix[4];         /* 0x2A0: getMatrix("fix_player") */
    b8 started;                         /* 0x2E0: preDraw ran once */
    f32 touchTime;                      /* 0x2E4: touches count after 0.2 seconds */
    b8 kicked;                          /* 0x2E8: message "kick" */
    u8 pad2E9[0x2F0 - 0x2E9];
    RopeEntityPosture posture;          /* 0x2F0 */
    u8 vectorMap[0xD0];                 /* 0x3E0: query("iVectorMap"), points by name: "start", "end", ... */
    s32 messages[2];                    /* 0x4B0: query("MessagePipe") */
    b8 ending;                          /* 0x4B8: message "deactive", removes the rope after a second */
    const void *trapRender;             /* 0x4BC: query("iTrapRender") */
    struct RopeEntity *trapOwner;              /* 0x4C0: itself */
    s32 frames;                         /* 0x4C4 */
    b8 playerNear;                      /* 0x4C8: touched at shape 120 */
    b8 playerAround;                    /* 0x4C9: touched at shape 140, which is larger */
    b8 wasAround;                       /* 0x4CA */
    struct Model *model;                       /* 0x4CC, or 0 */
    b8 f4D0;
    u8 modelHidden;                     /* 0x4D1 */
    f32 endTime;                        /* 0x4D4: since ending is set */
    s32 touchedSegment;                 /* 0x4D8 */
    u8 pad4DC[0x4E0 - 0x4DC];
#ifdef __cplusplus

    RopeEntity();
    virtual ~RopeEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};
#else
} RopeEntity;
#endif
                                     /* 0x4E0 */

#endif
