#ifndef GAME_ENTITY_STATIONCAMERAENTITY_H
#define GAME_ENTITY_STATIONCAMERAENTITY_H

#include "game/entity.h"

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct StationCameraEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} StationCameraEntityTransform;

/* A sector: a range of directions with its own place, or empty. */
typedef struct StationCameraEntityFirstRow {
    f32 range, axisLength, nearLength; /* "r_range", "len_axis", "l_near": of the whole object */
    f32 from, to;                   /* "cut_pi_0_min", "cut_pi_0_max": degrees */
    SimdOctaword place;           /* 0x20: "cut_pi_0_tag", name of a transform */
} StationCameraEntityFirstRow;

typedef struct StationCameraEntityRow {
    f32 previousDrag;               /* "cut_pi_0_drg": belongs to the row before this one */
    f32 from, to;                   /* "cut_pi_1_min", "cut_pi_1_max" */
    SimdOctaword place;           /* 0x10: "cut_pi_1_tag" */
} StationCameraEntityRow;

#ifdef __cplusplus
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
#endif

struct StationCameraEntitySector;

/* The layout of std::vector. */
typedef struct StationCameraEntitySectors { struct StationCameraEntitySector **begin, **end, **limit; } StationCameraEntitySectors;

/* A camera at a fixed place that looks at the player. */
#ifdef __cplusplus
struct StationCameraEntity : Entity {
#else
typedef struct StationCameraEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
#ifdef __cplusplus
    StationCameraEntitySettings settings; /* 0x060 */
#else
    u8 settings[0x210];
#endif
    StationCameraEntityTransform transform; /* 0x270 */
    void *states;                       /* 0x2E0: state machine */
    void *camera;                       /* 0x2E4 */
    void *secondCamera;                 /* 0x2E8: "StationCam" */
    u8 pad2EC[0x2F0 - 0x2EC];
    SimdVector f2F0;
    SimdVector eye, look;               /* 0x300: what camera gets in each frame */
    f32 time;                           /* 0x320 */
    StationCameraEntitySectors sectors; /* 0x324: one for each row with valid angles */
    s32 frames;                         /* 0x330 */
    s32 messages[2];                    /* 0x334: query("MessagePipe") */
    b8 escaping;                        /* 0x33C */
    u8 pad33D[0x340 - 0x33D];
#ifdef __cplusplus

    StationCameraEntity();
    virtual ~StationCameraEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};
#else
} StationCameraEntity;
#endif
                                     /* 0x340 */

#endif
