#ifndef GAME_ENEMIES_GROUND_BEHAVIOR_H
#define GAME_ENEMIES_GROUND_BEHAVIOR_H

#include "game/types.h"

struct Body;
struct Default;
struct Handler;
struct Kind;
struct Res;
struct VObj;

/* 0x6F0 bytes. Table of virtual functions: GroundBehavior_vtable. */
typedef struct GroundBehavior {
    const void *vtable;                 /* 0x00 */
    b8 head_active;                     /* 0x04 */
    u8 pad05[0x8 - 0x5];
    struct Res *actor;                  /* 0x08: also owner */
    s32 first;                          /* 0x0C: also start */
    s32 last;                           /* 0x10: also cursor */
    void *state;                        /* 0x14: also state_ops */
    struct GroundBehavior *state_owner;     /* 0x18 */
    s32 state_value;                    /* 0x1C: also state */
    void *current;                      /* 0x20: also state, part20, part20_node */
    struct Body *current_body;          /* 0x24: also part20_data, state_body */
    u8 pad28[0x34 - 0x28];
    s32 unknown_34;                     /* 0x34 */
    void *unknown_38;                   /* 0x38 */
    u8 pad3C[0x40 - 0x3C];
    void *current_item;                 /* 0x40: also state_item */
    s32 current_timer;                  /* 0x44: also state_timer */
    b8 current_flag;                    /* 0x48: also state_flag */
    u8 pad49[0x4A - 0x49];
    b8 current_active;                  /* 0x4A: also state_active */
    u8 pad4B[0x50 - 0x4B];
    void *part50;                       /* 0x50: also motion, part50_node, motion_vt */
    struct Body *part50_data;           /* 0x54: also motion_body */
    u8 pad58[0x70 - 0x58];
    SimdVector motion_target;           /* 0x70 */
    s32 unknown_80;                     /* 0x80 */
    struct Handler *motion_handler;     /* 0x84 */
    u8 pad88[0x94 - 0x88];
    f32 motion_limit;                   /* 0x94 */
    u8 pad98[0xA8 - 0x98];
    f32 motion_reach;                   /* 0xA8 */
    s32 motion_mode;                    /* 0xAC */
    f32 motion_elapsed;                 /* 0xB0 */
    f32 motion_duration;                /* 0xB4 */
    b8 motion_flag;                     /* 0xB8 */
    b8 motion_enabled;                  /* 0xB9 */
    u8 padBA[0xBC - 0xBA];
    f32 unknown_BC;                     /* 0xBC */
    void *partC0;                       /* 0xC0: also partC0_node, vertical, partC0_node_ops */
    struct Body *partC0_data;           /* 0xC4: also vertical_body */
    s32 unknown_C8;                     /* 0xC8 */
    u8 padCC[0xDC - 0xCC];
    f32 vertical_duration;              /* 0xDC */
    u8 padE0[0xF0 - 0xE0];
    void *partF0;                       /* 0xF0: also partF0_node, partF0_node_ops */
    void *partF0_data;                  /* 0xF4 */
    s32 unknown_F8;                     /* 0xF8 */
    u8 padFC[0x180 - 0xFC];
    void *part180;                      /* 0x180: also part180_node, motion, turn */
    struct Body *part180_data;          /* 0x184: also motion_body, turn_body */
    u8 pad188[0x1A0 - 0x188];
    void *part1A0;                      /* 0x1A0: also part1A0_node, slide, part1A0_node_ops */
    struct Body *part1A0_data;          /* 0x1A4: also slide_body */
    s32 unknown_1A8;                    /* 0x1A8 */
    s32 unknown_1AC;                    /* 0x1AC */
    f32 unknown_1B0;                    /* 0x1B0 */
    u8 pad1B4[0x1C0 - 0x1B4];
    SimdVector unknown_1C0;             /* 0x1C0 */
    void *part1D0;                      /* 0x1D0: also part1D0_node, part1D0_node_ops */
    u8 pad1D4[0x1D8 - 0x1D4];
    s32 unknown_1D8;                    /* 0x1D8 */
    u8 pad1DC[0x210 - 0x1DC];
    void *part210;                      /* 0x210: also part210_node, part210_node_ops */
    s32 part210_data;                   /* 0x214 */
    s32 unknown_218;                    /* 0x218 */
    u8 pad21C[0x260 - 0x21C];
    void *t260;                         /* 0x260: also t260_ops */
    u8 pad264[0x290 - 0x264];
    void *t290;                         /* 0x290: also t290_ops */
    u8 pad294[0x2C0 - 0x294];
    void *part2C0;                      /* 0x2C0: also part2C0_node, part2C0_node_ops */
    u8 pad2C4[0x2C8 - 0x2C4];
    void *unknown_2C8;                  /* 0x2C8 */
    u8 pad2CC[0x340 - 0x2CC];
    void *part340;                      /* 0x340: also part340_node, part340_node_ops */
    u8 pad344[0x348 - 0x344];
    void *unknown_348;                  /* 0x348 */
    u8 pad34C[0x3B0 - 0x34C];
    void *state_vt;                     /* 0x3B0: also state, mover, mover_node */
    void *state_actor;                  /* 0x3B4: also sub, mover_data */
    u8 pad3B8[0x3D4 - 0x3B8];
    s32 unknown_3D4;                    /* 0x3D4 */
    s32 state_kind;                     /* 0x3D8 */
    void *state_item;                   /* 0x3DC */
    void *e3E0;                         /* 0x3E0: also e3E0_ops */
    struct GroundBehavior *e3E0_owner;      /* 0x3E4 */
    u8 pad3E8[0x3F0 - 0x3E8];
    void *goal;                         /* 0x3F0: also goal_vt */
    struct GroundBehavior *unknown_3F4;     /* 0x3F4 */
    s32 goal_source;                    /* 0x3F8 */
    f32 goal_elapsed;                   /* 0x3FC: also goal_radius */
    f32 goal_height;                    /* 0x400: also goal_count */
    f32 goal_offset;                    /* 0x404 */
    b8 goal_active;                     /* 0x408 */
    b8 goal_done;                       /* 0x409 */
    u8 pad40A[0x410 - 0x40A];
    SimdVector goal_position;           /* 0x410 */
    void *unknown_420;                  /* 0x420 */
    s32 unknown_424;                    /* 0x424 */
    struct GroundBehavior *unknown_428;     /* 0x428 */
    struct Handler *handler;            /* 0x42C */
    void *unknown_430;                  /* 0x430 */
    s32 unknown_434;                    /* 0x434 */
    struct GroundBehavior *unknown_438;     /* 0x438 */
    s32 blend;                          /* 0x43C: also handler */
    void *unknown_440;                  /* 0x440 */
    s32 unknown_444;                    /* 0x444 */
    struct GroundBehavior *unknown_448;     /* 0x448 */
    struct Handler *unknown_44C;        /* 0x44C: also handler */
    void *unknown_450;                  /* 0x450 */
    s32 unknown_454;                    /* 0x454 */
    struct GroundBehavior *unknown_458;     /* 0x458 */
    s32 unknown_45C;                    /* 0x45C */
    void *unknown_460;                  /* 0x460 */
    s32 unknown_464;                    /* 0x464 */
    struct GroundBehavior *unknown_468;     /* 0x468 */
    struct Handler *slideHandler;       /* 0x46C */
    void *unknown_470;                  /* 0x470 */
    s32 unknown_474;                    /* 0x474 */
    struct GroundBehavior *unknown_478;     /* 0x478 */
    s32 unknown_47C;                    /* 0x47C */
    void *unknown_480;                  /* 0x480 */
    s32 unknown_484;                    /* 0x484 */
    struct GroundBehavior *unknown_488;     /* 0x488 */
    s32 unknown_48C;                    /* 0x48C */
    void *unknown_490;                  /* 0x490 */
    s32 unknown_494;                    /* 0x494 */
    struct GroundBehavior *unknown_498;     /* 0x498 */
    s32 unknown_49C;                    /* 0x49C */
    void *unknown_4A0;                  /* 0x4A0 */
    s32 unknown_4A4;                    /* 0x4A4 */
    struct GroundBehavior *unknown_4A8;     /* 0x4A8 */
    s32 unknown_4AC;                    /* 0x4AC */
    struct VObj *animation;             /* 0x4B0: also link4B0 */
    struct Kind *link4B0_kind;          /* 0x4B4: also first_test */
    struct Default *link4B0_hook;       /* 0x4B8: also first_value */
    void *link4BC;                      /* 0x4BC: also primary, link4BC_node, primary_action */
    struct Kind *link4BC_kind;          /* 0x4C0: also primary_test */
    struct Default *link4BC_hook;       /* 0x4C4: also primary_value */
    void *primary;                      /* 0x4C8: also link4C8, link4C8_node, next */
    struct Kind *link4C8_kind;          /* 0x4CC: also primary_test */
    struct Default *link4C8_hook;       /* 0x4D0: also primary_value */
    struct VObj *link4D4;               /* 0x4D4: also steps */
    struct Kind *link4D4_kind;          /* 0x4D8: also second_test */
    struct Default *link4D4_hook;       /* 0x4DC: also second_value */
    struct VObj *link4E0;               /* 0x4E0: also last, link4E0_node */
    struct Kind *link4E0_kind;          /* 0x4E4: also last_test */
    struct Default *link4E0_hook;       /* 0x4E8: also last_value */
    void *link4EC;                      /* 0x4EC: also link4EC_node, first, first_action */
    struct Kind *link4EC_kind;          /* 0x4F0: also test, first_test */
    struct Default *link4EC_hook;       /* 0x4F4: also first_value */
    void *link4F8;                      /* 0x4F8: also link4F8_node, steps, first */
    struct Kind *link4F8_kind;          /* 0x4FC */
    struct Default *link4F8_hook;       /* 0x500 */
    void *link504;                      /* 0x504: also second, link504_node, second_action */
    struct Kind *link504_kind;          /* 0x508: also second_test */
    struct Default *link504_hook;       /* 0x50C: also second_value */
    void *link510;                      /* 0x510: also link510_node */
    struct Kind *link510_kind;          /* 0x514 */
    struct Default *link510_hook;       /* 0x518 */
    void *link51C;                      /* 0x51C: also link51C_node, third, third_action */
    struct Kind *link51C_kind;          /* 0x520: also third_test */
    struct Default *link51C_hook;       /* 0x524: also third_value */
    struct VObj *link528;               /* 0x528: also link528_node */
    struct Kind *link528_kind;          /* 0x52C */
    struct Default *link528_hook;       /* 0x530 */
    void *link534;                      /* 0x534: also link534_node */
    struct Kind *link534_kind;          /* 0x538 */
    struct Default *link534_hook;       /* 0x53C */
    void *link540;                      /* 0x540: also link540_node, extra */
    struct Kind *link540_kind;          /* 0x544 */
    struct Default *link540_hook;       /* 0x548 */
    void *v54C;                         /* 0x54C: also v54C_ops */
    void *v54C_view;                    /* 0x550 */
    void *v554;                         /* 0x554: also v554_ops */
    void *v554_view;                    /* 0x558 */
    u8 pad55C[0x560 - 0x55C];
    SimdVector destination;             /* 0x560 */
    SimdVector unit570;                 /* 0x570: also offset */
    f32 sweep;                          /* 0x580: also z580, sweep_angle, state */
    f32 z584;                           /* 0x584: also sweep_rate */
    f32 z588;                           /* 0x588: also sweep_limit */
    f32 sweep_radius;                   /* 0x58C */
    b8 on590;                           /* 0x590: also sweep_loose */
    u8 pad591[0x594 - 0x591];
    f32 z594;                           /* 0x594: also sweep_phase */
    f32 z598;                           /* 0x598: also sweep_delay */
    s8 z59C;                            /* 0x59C: also sweep_alternate */
    s8 z59D;                            /* 0x59D: also sweep_enabled */
    u8 pad59E[0x5A0 - 0x59E];
    s32 z5A0;                           /* 0x5A0 */
    b8 z5A4;                            /* 0x5A4: also sweep_done */
    u8 pad5A5[0x5A8 - 0x5A5];
    void *e5A8;                         /* 0x5A8: also e5A8_ops */
    struct GroundBehavior *e5A8_owner;      /* 0x5AC */
    s32 unknown_5B0;                    /* 0x5B0 */
    void *e5B4;                         /* 0x5B4: also e5B4_ops */
    struct GroundBehavior *e5B4_owner;      /* 0x5B8 */
    s32 unknown_5BC;                    /* 0x5BC */
    s32 unknown_5C0;                    /* 0x5C0 */
    u8 pad5C4[0x5D0 - 0x5C4];
    void *body;                         /* 0x5D0: also body_node, body_node_ops */
    u8 pad5D4[0x5D8 - 0x5D4];
    void *ctx;                          /* 0x5D8 */
    s32 elapsed;                        /* 0x5DC */
    SimdVector start;                   /* 0x5E0 */
    SimdVector target;                  /* 0x5F0 */
    SimdVector position;                /* 0x600 */
    f32 progress;                       /* 0x610 */
    f32 speed;                          /* 0x614 */
    b8 done;                            /* 0x618 */
    b8 paused;                          /* 0x619 */
    b8 failed;                          /* 0x61A */
    u8 pad61B[0x620 - 0x61B];
    void *link620;                      /* 0x620: also link620_node, fourth, travel */
    struct Kind *link620_kind;          /* 0x624: also fourth_test */
    struct Default *link620_hook;       /* 0x628: also fourth_value */
    void *direction;                    /* 0x62C */
    s32 z630;                           /* 0x630 */
    u8 pad634[0x638 - 0x634];
    s32 z638;                           /* 0x638 */
    s32 z63C;                           /* 0x63C */
    struct Default *z640;               /* 0x640 */
    void *t644;                         /* 0x644 */
    s32 unknown_648;                    /* 0x648 */
    struct GroundBehavior *a64C;            /* 0x64C */
    b8 active;                          /* 0x650 */
    u8 pad651[0x654 - 0x651];
    s32 z654;                           /* 0x654: also index */
    s32 z658;                           /* 0x658 */
    u8 pad65C[0x660 - 0x65C];
    s16 ids[6];                         /* 0x660: also sequence */
    u8 pad66C[0x690 - 0x66C];
    s32 mode;                           /* 0x690: also z690 */
    s32 z694;                           /* 0x694 */
    u8 pad698[0x6A0 - 0x698];
    SimdVector contact;                 /* 0x6A0: also matrix */
    SimdVector contact_y;               /* 0x6B0: also matrix_y */
    SimdVector contact_z;               /* 0x6C0: also matrix_z */
    SimdVector contact_w;               /* 0x6D0: also matrix_w */
    s8 z6E0;                            /* 0x6E0: also active */
    u8 pad6E1[0x6F0 - 0x6E1];
} GroundBehavior;

#endif
