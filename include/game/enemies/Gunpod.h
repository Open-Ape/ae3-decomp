#ifndef GAME_ENEMIES_GUNPOD_H
#define GAME_ENEMIES_GUNPOD_H

#include "game/types.h"

struct Elephant;
struct ClipTable;
struct Default;
struct Kind;
struct Model;

/* Table of virtual functions: Gunpod_vtable. */
typedef struct Gunpod {
    const void *vtable;                 /* 0x00 */
    void *owner;                        /* 0x04 */
    s32 work;                           /* 0x08 */
    u8 pad0C[0x10 - 0xC];
    struct Model *model;                /* 0x10: also work_field8 */
    struct ClipTable *clips;            /* 0x14: also work_fieldC */
    s32 work_field10;                   /* 0x18 */
    u8 pad1C[0x20 - 0x1C];
    u8 view[656];                       /* 0x20 */
    void *part2B0;                      /* 0x2B0: also part2B0_node, part2B0_node_ops */
    u8 part2B0_data[108];               /* 0x2B4 */
    void *event320;                     /* 0x320: also event320_ops */
    struct Gunpod *event320_owner;  /* 0x324 */
    u8 pad328[0x340 - 0x328];
    void *link340;                      /* 0x340: also link340_node */
    struct Kind *link340_kind;          /* 0x344 */
    struct Default *link340_hook;       /* 0x348 */
    void *part34C;                      /* 0x34C: also part34C_node, part34C_node_ops */
    u8 part34C_data[36];                /* 0x350 */
    void *link374;                      /* 0x374: also link374_node */
    struct Kind *link374_kind;          /* 0x378 */
    struct Default *link374_hook;       /* 0x37C */
    void *part380;                      /* 0x380: also part380_node, part380_node_ops */
    u8 part380_data[20];                /* 0x384 */
    void *link398;                      /* 0x398: also link398_node */
    struct Kind *link398_kind;          /* 0x39C */
    struct Default *link398_hook;       /* 0x3A0 */
    void *part3A4;                      /* 0x3A4: also part3A4_node, part3A4_node_ops */
    struct Default *part3A4_hook;       /* 0x3A8 */
    f32 part3A4_data;                   /* 0x3AC */
    f32 unknown_3B0;                    /* 0x3B0 */
    s32 unknown_3B4;                    /* 0x3B4 */
    void *state3B8;                     /* 0x3B8: also state3B8_ops */
    struct Elephant *state3B8_owner;  /* 0x3BC */
    s32 state3B8_value;                 /* 0x3C0 */
    void *link3C4;                      /* 0x3C4: also link3C4_node */
    struct Kind *link3C4_kind;          /* 0x3C8 */
    struct Default *link3C4_hook;       /* 0x3CC */
    void *state3D0;                     /* 0x3D0: also state3D0_ops */
    void *state3D0_owner;               /* 0x3D4 */
    void *target;                       /* 0x3D8: also state3D0_value */
    u8 pad3DC[0x3E0 - 0x3DC];
    s32 pivot;                          /* 0x3E0 */
    s32 barrel;                         /* 0x3E4 */
    f32 tiltX;                          /* 0x3E8: also yaw */
    f32 tiltY;                          /* 0x3EC: also pitch */
    s32 kind;                           /* 0x3F0 */
    u8 pad3F4[0x3F8 - 0x3F4];
    f32 timer;                          /* 0x3F8 */
    f32 interval;                       /* 0x3FC */
    u8 component[4];                    /* 0x400: also sub, body400 */
    u8 pad404[0x4A0 - 0x404];
    u8 a4A0[4];                         /* 0x4A0 */
    u8 pad4A4[0x4AC - 0x4A4];
    f32 unknown_4AC;                    /* 0x4AC */
    u8 pad4B0[0x500 - 0x4B0];
    s32 unknown_500;                    /* 0x500 */
    u8 pad504[0x50C - 0x504];
    s32 unknown_50C;                    /* 0x50C */
    s32 unknown_510;                    /* 0x510 */
    u8 pad514[0x520 - 0x514];
    f32 unknown_520;                    /* 0x520 */
    u8 pad524[0x528 - 0x524];
    void *event528;                     /* 0x528: also event528_ops */
    struct Gunpod *event528_owner;  /* 0x52C */
} Gunpod;

#endif
