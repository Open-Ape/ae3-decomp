#ifndef GAME_VEHICLES_VEHICLEENTITY_006B7328_H
#define GAME_VEHICLES_VEHICLEENTITY_006B7328_H

#include "game/entity.h"

struct Model;
struct Spark;

/* Table of virtual functions: VehicleEntity_robot_vtable. */
#ifdef __cplusplus
struct VehicleEntity_robot : Entity {
#else
typedef struct VehicleEntity_robot {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    f32 health;                         /* 0x60 */
    f32 maximum;                        /* 0x64 */
    u8 pad68[0x338 - 0x68];
    u8 unknown_338;                     /* 0x338 */
    u8 pad339[0x754 - 0x339];
    u8 shake[28];                       /* 0x754 */
    void *fade;                         /* 0x770 */
    s32 unknown_774;                    /* 0x774 */
    char *fadeLimit;                    /* 0x778 */
    u8 unknown_77C;                     /* 0x77C */
    u8 pad77D[0x780 - 0x77D];
    SimdVector fadePosition;            /* 0x780 */
    SimdVector unknown_790;             /* 0x790 */
    f32 blink;                          /* 0x7A0 */
    u8 unknown_7A4;                     /* 0x7A4 */
    u8 pad7A5[0x7C0 - 0x7A5];
    SimdVector motion;                  /* 0x7C0: also motion_direction, model, direction */
    SimdVector motion_position;         /* 0x7D0: also target */
    u8 pad7E0[0x860 - 0x7E0];
    SimdVector motion_velocity;         /* 0x860 */
    SimdVector velocity;                /* 0x870 */
    SimdVector motion_spin;             /* 0x880 */
    u8 pad890[0x8A0 - 0x890];
    SimdVector unknown_8A0;             /* 0x8A0 */
    u8 pad8B0[0x8C0 - 0x8B0];
    f32 motion_mass;                    /* 0x8C0 */
    f32 motion_speed;                   /* 0x8C4 */
    f32 motion_range;                   /* 0x8C8 */
    u8 pad8CC[0x8D0 - 0x8CC];
    struct Model *model;                /* 0x8D0: also resource */
    b8 active;                          /* 0x8D4 */
    u8 pad8D5[0x8E0 - 0x8D5];
    SimdVector first;                   /* 0x8E0: also world */
    SimdVector first_y;                 /* 0x8F0: also world_y */
    SimdVector first_z;                 /* 0x900: also world_z */
    SimdVector first_w;                 /* 0x910: also world_w */
    SimdVector second;                  /* 0x920 */
    SimdVector second_y;                /* 0x930 */
    SimdVector second_z;                /* 0x940 */
    SimdVector second_w;                /* 0x950 */
    void *camera;                       /* 0x960: also handle */
    f32 space;                          /* 0x964: also turn */
    s32 unknown_968;                    /* 0x968: also state */
    u32 frames;                         /* 0x96C */
    f32 elapsed;                        /* 0x970: also step */
    f32 time;                           /* 0x974: also lift */
    f32 left;                           /* 0x978 */
    f32 right;                          /* 0x97C */
    s64 serial;                         /* 0x980 */
    f32 charge;                         /* 0x988 */
    f32 cooldown;                       /* 0x98C */
    b8 flag990;                         /* 0x990: also locked */
    b8 grounded;                        /* 0x991 */
    b8 turning;                         /* 0x992 */
    u8 pad993[0x994 - 0x993];
    f32 delay;                          /* 0x994 */
    struct Spark *spark;                /* 0x998: also other, target */
    void *buffer;                       /* 0x99C */
    void *target;                       /* 0x9A0: also state */
    u8 pad9A4[0x9B0 - 0x9A4];
    SimdVector marker;                  /* 0x9B0 */
    SimdOctaword effectName;            /* 0x9C0 */
    char effect[4];                     /* 0x9E0: also effect_id */
    u8 pad9E4[0x9F0 - 0x9E4];
    SimdVector unknown_9F0;             /* 0x9F0 */
    u8 padA00[0xA50 - 0xA00];
    f32 deadTime;                       /* 0xA50 */
    s32 countdown;                      /* 0xA54 */
    u8 padA58[0xA60 - 0xA58];
    u8 parts[784];                      /* 0xA60: also entries */
    s32 unknown_D70;                    /* 0xD70 */
#ifdef __cplusplus

    VehicleEntity_robot(const char *className, s32 size, const simd::Octaword &name, s32 kind)
        : Entity(className, size, name, kind) {}
};
#else
} VehicleEntity_robot;
#endif

#endif
