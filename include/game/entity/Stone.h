#ifndef GAME_ENTITY_STONE_H
#define GAME_ENTITY_STONE_H

#include "game/entity.h"

/* What query("Trigger") returns: a switch with its own table. */
struct StoneTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 time;
    bool next;              /* preDraw copies it to on */
};

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct StoneTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What the object is made from. 0xF0 bytes. The names of script_new_ent_Stone are in quotes. */
struct StoneSettings {
    simd::Octaword name;
    simd::Octaword model;           /* 0x20 */
    simd::Octaword animation;       /* 0x40 */
    simd::Octaword path;            /* 0x60: "path_name", or empty */
    f32 startTime;                  /* 0x80: "init_pos", time on the path */
    f32 startHeight;                /* 0x84: "init_altitude" */
    f32 size;                       /* 0x88: "r_cube" */
    simd::Octaword start, end;      /* 0x90: "tag_start", "tag_end": it can be moved from one to the other, or empty */
    simd::Octaword fallStop;        /* 0xD0: "tag_fallstop" */
};

/* The layout of std::vector. */
struct StoneParts { void **begin, **end, **limit; };

/* A block that the player moves, along a path or between two places. */
struct Stone : Entity {
    u8 pad58[8];
    StoneSettings settings;             /* 0x060 */
    StoneParts parts;                   /* 0x150: body is the first */
    StoneParts moreParts;               /* 0x15C */
    StoneTrigger trigger;               /* 0x168 */
    void *path;                         /* 0x180, or 0 */
    void *body;                         /* 0x184: the model with its position */
    s32 state;                          /* 0x188: 2 while it moves along the path */
    bool grounded;                      /* 0x18C */
    simd::Vector ground;                /* 0x190: the lowest ground under its corners */
    void *label;                        /* 0x1A0 */
    s32 pushRequest[3];                 /* 0x1A4 */
    simd::Vector playerPosition;        /* 0x1B0 */
    bool pushed;                        /* 0x1C0: by the player in this frame */
    s32 frames;                         /* 0x1C4 */
    simd::Vector direction;             /* 0x1D0: of the path */
    f32 pathTime, pathGoal;             /* 0x1E0 */
    s32 stateFrames;                    /* 0x1E8 */
    bool moved;                         /* 0x1EC */
    f32 moveTime;                       /* 0x1F0 */
    bool betweenPlaces;                 /* 0x1F4: it uses start, end and fallStop instead of the path */
    StoneTransform start, end, fallStop; /* 0x200 */
    s32 placeState;                     /* 0x350: state of the movement between the places */
    simd::Vector lastPosition;          /* 0x360 */
    f32 idleTime, fallTime;             /* 0x370 */
    s32 steps;                          /* 0x378 */
    f32 sign;                           /* 0x37C: 1 to the end, -1 back */
    bool touched;                       /* 0x380: by the player */
    s32 sound;                          /* 0x384 */
    bool atEnd;                         /* 0x388 */
    f32 time;                           /* 0x38C */
    f32 f390;

    Stone();
    virtual ~Stone() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};                                      /* 0x3A0 */

#endif
