#ifndef GAME_ENTITY_STATIONCAMERAENTITY_H
#define GAME_ENTITY_STATIONCAMERAENTITY_H

#include "game/entity.h"

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct StationCameraEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* A sector: a range of directions with its own place, or empty. */
struct StationCameraEntityFirstRow {
    f32 range, axisLength, nearLength; /* "r_range", "len_axis", "l_near": of the whole object */
    f32 from, to;                   /* "cut_pi_0_min", "cut_pi_0_max": degrees */
    simd::Octaword place;           /* 0x20: "cut_pi_0_tag", name of a transform */
};

struct StationCameraEntityRow {
    f32 previousDrag;               /* "cut_pi_0_drg": belongs to the row before this one */
    f32 from, to;                   /* "cut_pi_1_min", "cut_pi_1_max" */
    simd::Octaword place;           /* 0x10: "cut_pi_1_tag" */
};

/* What the object is made from. 0x210 bytes. The names of script_new_ent_StationCamera are in quotes. */
struct StationCameraEntitySettings {
    simd::Octaword f000;
    simd::Octaword name;            /* 0x020 */
    simd::Octaword place;           /* 0x040: "tag_name", name of its transform */
    StationCameraEntityFirstRow firstRow; /* 0x060 */
    StationCameraEntityRow rows[7]; /* 0x0A0 */
    f32 lastDrag;                   /* 0x1F0: "cut_pi_7_drg" */
    f32 timeEnabled __attribute__((aligned(16))); /* 0x200: seconds of the change to this camera */
    f32 timeDisabled;               /* 0x204: seconds of the change back */
};

struct StationCameraEntitySector;

/* The layout of std::vector. */
struct StationCameraEntitySectors { StationCameraEntitySector **begin, **end, **limit; };

/* A camera at a fixed place that looks at the player. */
struct StationCameraEntity : Entity {
    u8 pad58[8];
    StationCameraEntitySettings settings; /* 0x060 */
    StationCameraEntityTransform transform; /* 0x270 */
    void *states;                       /* 0x2E0: state machine */
    void *camera;                       /* 0x2E4 */
    void *secondCamera;                 /* 0x2E8: "StationCam" */
    simd::Vector f2F0;
    simd::Vector eye, look;             /* 0x300: what camera gets in each frame */
    f32 time;                           /* 0x320 */
    StationCameraEntitySectors sectors; /* 0x324: one for each row with valid angles */
    s32 frames;                         /* 0x330 */
    s32 messages[2];                    /* 0x334: query("MessagePipe") */
    bool escaping;                      /* 0x33C */

    StationCameraEntity();
    virtual ~StationCameraEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};                                      /* 0x340 */

#endif
