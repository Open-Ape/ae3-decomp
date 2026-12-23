#ifndef GAME_ENTITY_ROPEENTITY_H
#define GAME_ENTITY_ROPEENTITY_H

#include "game/entity.h"

/* The virtual table is in the data of the game. */
#pragma interface

struct Model;

/* What query("Trigger") returns: a switch with its own table. */
struct RopeEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 time;
    bool next;              /* preDraw copies it to on */
    bool locked;            /* next has no effect */
};

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct RopeEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What the object is made from. 0x120 bytes. The names of script_new_ent_Rope are in quotes. */
struct RopeEntitySettings {
    simd::Octaword f000;
    simd::Octaword name;            /* 0x020 */
    simd::Octaword start, end;      /* 0x040: "tag_start", "tag_end": transforms it hangs between */
    simd::Octaword model;           /* 0x080: hangs at its end, or empty */
    f32 velocityFriction;           /* 0x0A0 */
    f32 springConstant;             /* 0x0A4 */
    bool runtime;                   /* 0x0A8: "flg_runtime", takes the two points below instead of start and end */
    simd::Vector startPoint, endPoint; /* 0x0B0 */
    f32 throwingTime;               /* 0x0D0 */
    simd::Octaword target;          /* 0x0E0: "target_kite", the object it is locked to, or empty */
    bool kickAtOnce;                /* 0x100: "imm_kick" */
    f32 f104, f108;
    f32 centerDown;                 /* 0x10C */
    f32 roll;                       /* 0x110: "adj_z_rot" */
    bool idle;                      /* 0x114: "b_idle" */
    bool forceDraw;                 /* 0x115 */
};

struct RopeEntitySegment;
struct RopeEntityPoint;

/* The layout of std::vector. */
struct RopeEntitySegments { RopeEntitySegment **begin, **end, **limit; };
struct RopeEntityPoints { RopeEntityPoint **begin, **end, **limit; };

/* What query("iPosture") returns: the transforms of this and the last frame. */
struct RopeEntityPosture {
    const void *vtable;
    RopeEntityTransform last, next; /* preDraw copies next to last */
};

/* A rope between two points, made of segments. */
struct RopeEntity : Entity {
    u8 pad58[8];
    RopeEntitySettings settings;        /* 0x060 */
    RopeEntityTransform start, end;     /* 0x180 */
    RopeEntitySegments segments;        /* 0x260 */
    RopeEntityPoints points;            /* 0x26C */
    f32 step;                           /* 0x278: length of a segment */
    f32 length;                         /* 0x27C */
    void *states;                       /* 0x280: state machine */
    RopeEntityTrigger trigger;          /* 0x284 */
    RopeEntity *owner;                  /* 0x29C: itself */
    simd::Vector playerMatrix[4];       /* 0x2A0: getMatrix("fix_player") */
    bool started;                       /* 0x2E0: preDraw ran once */
    f32 touchTime;                      /* 0x2E4: touches count after 0.2 seconds */
    bool kicked;                        /* 0x2E8: message "kick" */
    RopeEntityPosture posture;          /* 0x2F0 */
    u8 vectorMap[0xD0];                 /* 0x3E0: query("iVectorMap"), points by name: "start", "end", ... */
    s32 messages[2];                    /* 0x4B0: query("MessagePipe") */
    bool ending;                        /* 0x4B8: message "deactive", removes the rope after a second */
    const void *trapRender;             /* 0x4BC: query("iTrapRender") */
    RopeEntity *trapOwner;              /* 0x4C0: itself */
    s32 frames;                         /* 0x4C4 */
    bool playerNear;                    /* 0x4C8: touched at shape 120 */
    bool playerAround;                  /* 0x4C9: touched at shape 140, which is larger */
    bool wasAround;                     /* 0x4CA */
    Model *model;                       /* 0x4CC, or 0 */
    bool f4D0;
    u8 modelHidden;                     /* 0x4D1 */
    f32 endTime;                        /* 0x4D4: since ending is set */
    s32 touchedSegment;                 /* 0x4D8 */

    RopeEntity();
    virtual ~RopeEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};                                      /* 0x4E0 */

#endif
