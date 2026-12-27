#ifndef GAME_VEHICLES_VEHICLEENTITY_CAR_H
#define GAME_VEHICLES_VEHICLEENTITY_CAR_H

#include "game/entity.h"

struct Model;

/* Table of virtual functions: VehicleEntity_car_vtable. */
#ifdef __cplusplus
struct VehicleEntity_car : Entity {
#else
typedef struct VehicleEntity_car {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    f32 life;                           /* 0x60 */
    u8 pad64[0x310 - 0x64];
    u8 spawn[1092];                     /* 0x310 */
    u8 clock[28];                       /* 0x754 */
    u8 effect[16];                      /* 0x770 */
    SimdVector origin;                  /* 0x780 */
    u8 pad790[0x7A0 - 0x790];
    u8 fade[32];                        /* 0x7A0 */
    SimdVector rotation;                /* 0x7C0: also body */
    SimdVector unknown_7D0;             /* 0x7D0: also position */
    u8 pad7E0[0x860 - 0x7E0];
    SimdVector slide;                   /* 0x860 */
    SimdVector velocity;                /* 0x870: also pos */
    SimdVector spin;                    /* 0x880 */
    u8 pad890[0x8A0 - 0x890];
    SimdVector acceleration;            /* 0x8A0 */
    u8 pad8B0[0x8C0 - 0x8B0];
    f32 mass;                           /* 0x8C0 */
    f32 limit;                          /* 0x8C4 */
    u8 pad8C8[0x8D0 - 0x8C8];
    SimdVector wheels[4];               /* 0x8D0: also probes */
    u8 pad910[0x920 - 0x910];
    SimdVector steer;                   /* 0x920: also up */
    SimdVector transform;               /* 0x930 */
    SimdVector transform_y;             /* 0x940: also up */
    SimdVector transform_z;             /* 0x950 */
    SimdVector transform_w;             /* 0x960 */
    SimdVector drawTransform;           /* 0x970 */
    SimdVector drawTransform_y;         /* 0x980 */
    SimdVector drawTransform_z;         /* 0x990 */
    SimdVector drawTransform_w;         /* 0x9A0 */
    b8 brake;                           /* 0x9B0 */
    b8 flag9B1;                         /* 0x9B1: also turning */
    b8 boost;                           /* 0x9B2: also active */
    b8 contact;                         /* 0x9B3 */
    b8 skid;                            /* 0x9B4 */
    b8 frozen;                          /* 0x9B5 */
    u8 pad9B6[0x9B8 - 0x9B6];
    f32 response;                       /* 0x9B8 */
    u8 pad9BC[0x9C0 - 0x9BC];
    SimdVector unknown_9C0;             /* 0x9C0 */
    u8 pad9D0[0xA20 - 0x9D0];
    struct Model *model;                /* 0xA20 */
    b8 player;                          /* 0xA24 */
    u8 padA25[0xA28 - 0xA25];
    s32 unknown_A28;                    /* 0xA28: also state */
    f32 wheelSpin;                      /* 0xA2C: also spin */
    f32 wheelAngle;                     /* 0xA30 */
    f32 amount;                         /* 0xA34 */
    f32 input;                          /* 0xA38 */
    s32 page;                           /* 0xA3C */
    u8 padA40[0xA50 - 0xA40];
    SimdVector mapScale;                /* 0xA50 */
    SimdVector mapOffset;               /* 0xA60 */
    b8 goal;                            /* 0xA70: also goal_ready */
    u8 padA71[0xAA0 - 0xA71];
    SimdVector goal_matrix;             /* 0xAA0 */
    SimdVector goal_matrix_y;           /* 0xAB0 */
    SimdVector goal_matrix_z;           /* 0xAC0 */
    SimdVector goal_matrix_w;           /* 0xAD0 */
    s32 unknown_AE0;                    /* 0xAE0 */
    u8 padAE4[0xAF0 - 0xAE4];
    SimdVector motion;                  /* 0xAF0 */
    SimdVector unknown_B00;             /* 0xB00 */
    SimdVector unknown_B10;             /* 0xB10 */
    SimdVector unknown_B20;             /* 0xB20 */
    f32 unknown_B30;                    /* 0xB30 */
    u8 padB34[0xB3C - 0xB34];
    f32 unknown_B3C;                    /* 0xB3C */
    f32 unknown_B40;                    /* 0xB40 */
    s32 unknown_B44;                    /* 0xB44 */
    u8 unknown_B48;                     /* 0xB48 */
    u8 padB49[0xB4C - 0xB49];
    f32 unknown_B4C;                    /* 0xB4C */
    f32 unknown_B50;                    /* 0xB50 */
    s32 unknown_B54;                    /* 0xB54 */
    s32 unknown_B58;                    /* 0xB58 */
    s32 unknown_B5C;                    /* 0xB5C */
    s32 unknown_B60;                    /* 0xB60 */
    s32 unknown_B64;                    /* 0xB64 */
    s32 unknown_B68;                    /* 0xB68 */
    s32 unknown_B6C;                    /* 0xB6C */
    u8 padB70[0xB80 - 0xB70];
    void *unknown_B80;                  /* 0xB80 */
    u8 right[4];                        /* 0xB84 */
    u8 left[4];                         /* 0xB88 */
    s32 unknown_B8C;                    /* 0xB8C */
    s32 direction;                      /* 0xB90 */
    s32 jointL;                         /* 0xB94 */
    s32 jointR;                         /* 0xB98 */
    b8 boosting;                        /* 0xB9C */
    u8 padB9D[0xBA0 - 0xB9D];
    SimdOctaword normalName;            /* 0xBA0 */
    SimdOctaword boostName;             /* 0xBC0 */
    u8 exhaust[8];                      /* 0xBE0 */
    u8 padBE8[0xC10 - 0xBE8];
    u8 lamps[8];                        /* 0xC10 */
    u8 padC18[0xC20 - 0xC18];
    SimdOctaword brakeName;             /* 0xC20 */
    u8 brakes[8];                       /* 0xC40 */
    u8 padC48[0xC50 - 0xC48];
    SimdOctaword skidName;              /* 0xC50 */
    u8 skidFx[16];                      /* 0xC70 */
    SimdOctaword dustName;              /* 0xC80 */
    u8 dustFx[16];                      /* 0xCA0 */
    u8 arrived;                         /* 0xCB0: also played */
    u8 padCB1[0xCC0 - 0xCB1];
    SimdVector exhaustOffset;           /* 0xCC0 */
    SimdOctaword exhaustName;           /* 0xCD0 */
    u8 unknown_CF0[4];                  /* 0xCF0: also exhaust */
    u8 padCF4[0xD00 - 0xCF4];
    u8 sound[16];                       /* 0xD00 */
    u8 padD10[0xD54 - 0xD10];
    s32 unknown_D54;                    /* 0xD54 */
    u8 padD58[0xD90 - 0xD58];
    s32 countdown;                      /* 0xD90 */
#ifdef __cplusplus

    VehicleEntity_car(const char *className, s32 size, const simd::Octaword &name, s32 kind)
        : Entity(className, size, name, kind) {}
};
#else
} VehicleEntity_car;
#endif

#endif
