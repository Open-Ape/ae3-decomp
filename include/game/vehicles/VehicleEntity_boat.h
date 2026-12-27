#ifndef GAME_VEHICLES_VEHICLEENTITY_BOAT_H
#define GAME_VEHICLES_VEHICLEENTITY_BOAT_H

#include "game/types.h"

struct Model;

/* 0xBC0 bytes. Table of virtual functions: VehicleEntity_boat_vtable. */
typedef struct VehicleEntity_boat {
    const void *vtable;                 /* 0x00 */
    u8 pad04[0x30 - 0x4];
    SimdVector position;                /* 0x30 */
    u8 pad40[0x7C0 - 0x40];
    SimdOctaword motion;                /* 0x7C0: also rigid */
    u8 pad7E0[0x860 - 0x7E0];
    SimdVector velocity;                /* 0x860 */
    u8 pad870[0x880 - 0x870];
    SimdVector spin;                    /* 0x880 */
    u8 pad890[0x8C0 - 0x890];
    f32 mass;                           /* 0x8C0 */
    f32 unknown_8C4;                    /* 0x8C4 */
    u8 pad8C8[0x8D0 - 0x8C8];
    struct Model *model;                /* 0x8D0 */
    u8 pad8D4[0x8E0 - 0x8D4];
    SimdVector world;                   /* 0x8E0 */
    SimdVector world_y;                 /* 0x8F0 */
    SimdVector world_z;                 /* 0x900 */
    SimdVector world_w;                 /* 0x910: also world_pos */
    SimdVector planes[6];               /* 0x920 */
    SimdVector points[4];               /* 0x980 */
    u8 active;                          /* 0x9C0: also dirty */
    u8 pad9C1[0x9C4 - 0x9C1];
    f32 left;                           /* 0x9C4 */
    f32 right;                          /* 0x9C8 */
    u8 pad9CC[0x9D0 - 0x9CC];
    SimdVector unknown_9D0;             /* 0x9D0 */
    SimdVector unknown_9E0;             /* 0x9E0 */
    SimdVector unknown_9F0;             /* 0x9F0 */
    SimdVector unknown_A00;             /* 0xA00 */
    SimdVector unknown_A10;             /* 0xA10 */
    SimdVector unknown_A20;             /* 0xA20 */
    SimdVector unknown_A30;             /* 0xA30 */
    SimdVector leftTarget;              /* 0xA40 */
    SimdVector unknown_A50;             /* 0xA50 */
    SimdVector unknown_A60;             /* 0xA60 */
    SimdVector unknown_A70;             /* 0xA70 */
    SimdVector rightTarget;             /* 0xA80 */
    b8 leftAim;                         /* 0xA90 */
    b8 rightAim;                        /* 0xA91 */
    u8 padA92[0xA94 - 0xA92];
    s32 leftJoint;                      /* 0xA94 */
    s32 rightJoint;                     /* 0xA98 */
    s32 feet;                           /* 0xA9C */
    s32 unknown_AA0;                    /* 0xAA0 */
    s32 unknown_AA4;                    /* 0xAA4 */
    s32 unknown_AA8;                    /* 0xAA8 */
    u8 down;                            /* 0xAAC */
    u8 unknown_AAD;                     /* 0xAAD */
    char ripple[4];                     /* 0xAAE: also ripple_id */
    u8 padAB2[0xAC0 - 0xAB2];
    SimdOctaword lift;                  /* 0xAC0 */
    SimdOctaword land;                  /* 0xAE0 */
    SimdOctaword dust;                  /* 0xB00 */
    s16 trails;                         /* 0xB20 */
    s16 unknown_B22;                    /* 0xB22 */
    s16 unknown_B24;                    /* 0xB24 */
    s16 unknown_B26;                    /* 0xB26 */
    f32 timer;                          /* 0xB28 */
    f32 waterHeight;                    /* 0xB2C: also height */
    f32 thrust;                         /* 0xB30: also speed */
    s32 frames;                         /* 0xB34: also frame */
    s32 unknown_B38;                    /* 0xB38 */
    u8 padB3C[0xB40 - 0xB3C];
    SimdOctaword on;                    /* 0xB40 */
    SimdOctaword off;                   /* 0xB60 */
    SimdVector pos;                     /* 0xB80: also effectOffset */
    SimdOctaword effectName;            /* 0xB90 */
    char effect[4];                     /* 0xBB0: also effect_id */
    u8 padBB4[0xBC0 - 0xBB4];
} VehicleEntity_boat;

#endif
