#ifndef GAME_ENEMIES_ENEMY_SHIELD_H
#define GAME_ENEMIES_ENEMY_SHIELD_H

#include "game/types.h"

struct Default;
struct Kind;

/* Table of virtual functions: enemy_Shield_vtable. */
typedef struct enemy_Shield {
    const void *vtable;                 /* 0x00 */
    s32 value;                          /* 0x04 */
    s32 base;                           /* 0x08: also base_first */
    void *base_second;                  /* 0x0C */
    u8 pad10[0x20 - 0x10];
    void *base_third;                   /* 0x20 */
    u8 pad24[0x30 - 0x24];
    u8 body[656];                       /* 0x30 */
    SimdVector unknown_2C0;             /* 0x2C0 */
    SimdVector unknown_2D0;             /* 0x2D0 */
    f32 unknown_2E0;                    /* 0x2E0 */
    u8 pad2E4[0x2F0 - 0x2E4];
    SimdVector unknown_2F0;             /* 0x2F0 */
    s64 serial;                         /* 0x300 */
    u8 pad308[0x310 - 0x308];
    void *partA;                        /* 0x310: also partA_node, partA_node_ops */
    u8 pad314[0x324 - 0x314];
    struct Default *partA_first;        /* 0x324 */
    struct Default *partA_second;       /* 0x328 */
    u8 pad32C[0x339 - 0x32C];
    s8 partA_ready;                     /* 0x339 */
    u8 pad33A[0x33C - 0x33A];
    void *stateA;                       /* 0x33C: also stateA_ops */
    void *stateA_owner;                 /* 0x340 */
    s32 stateA_value;                   /* 0x344 */
    void *eventA;                       /* 0x348: also eventA_ops */
    void *eventA_owner;                 /* 0x34C */
    void *linkA;                        /* 0x350: also linkA_node */
    struct Kind *linkA_kind;            /* 0x354 */
    struct Default *linkA_hook;         /* 0x358 */
    void *partB;                        /* 0x35C: also partB_node, partB_node_ops */
    u8 pad360[0x364 - 0x360];
    struct Default *partB_hook;         /* 0x364 */
    u8 pad368[0x374 - 0x368];
    void *stateB;                       /* 0x374: also stateB_ops */
    void *stateB_owner;                 /* 0x378 */
    s32 stateB_value;                   /* 0x37C */
    void *linkB;                        /* 0x380: also linkB_node */
    struct Kind *linkB_kind;            /* 0x384 */
    struct Default *linkB_hook;         /* 0x388 */
    void *partC;                        /* 0x38C: also partC_node, partC_node_ops */
    struct Default *partC_hook;         /* 0x390 */
    f32 unknown_394;                    /* 0x394 */
    f32 unknown_398;                    /* 0x398 */
    s32 unknown_39C;                    /* 0x39C */
    void *stateC;                       /* 0x3A0: also stateC_ops */
    void *stateC_owner;                 /* 0x3A4 */
    s32 stateC_value;                   /* 0x3A8 */
    void *linkC;                        /* 0x3AC: also linkC_node */
    struct Kind *linkC_kind;            /* 0x3B0 */
    struct Default *linkC_hook;         /* 0x3B4 */
    void *view;                         /* 0x3B8: also view_ops */
    void *view_view;                    /* 0x3BC */
    f32 unknown_3C0;                    /* 0x3C0 */
    b8 enabled;                         /* 0x3C4 */
} enemy_Shield;

#endif
