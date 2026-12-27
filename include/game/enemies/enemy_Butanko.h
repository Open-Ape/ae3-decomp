#ifndef GAME_ENEMIES_ENEMY_BUTANKO_H
#define GAME_ENEMIES_ENEMY_BUTANKO_H

#include "game/types.h"

struct Anim;
struct Handler;
struct Model;
struct Param;
struct StepState;

/* Table of virtual functions: enemy_Butanko_vtable. */
typedef struct enemy_Butanko {
    const void *vtable;                 /* 0x00 */
    void *owner;                        /* 0x04 */
    s32 unknown_8;                      /* 0x08 */
    s32 unknown_C;                      /* 0x0C */
    s32 unknown_10;                     /* 0x10 */
    s32 unknown_14;                     /* 0x14 */
    s32 unknown_18;                     /* 0x18 */
    struct Param *param;                /* 0x1C: also cfg */
    struct Model *body;                 /* 0x20: also model, frame, object */
    s32 index;                          /* 0x24: also joint */
    s32 unknown_28;                     /* 0x28 */
    u8 pad2C[0x60 - 0x2C];
    SimdVector unknown_60;              /* 0x60 */
    u8 pad70[0x80 - 0x70];
    SimdVector unknown_80;              /* 0x80 */
    struct Anim *table;                 /* 0x90: also anim, res */
    s32 unknown_94;                     /* 0x94 */
    u8 pad98[0x330 - 0x98];
    SimdVector direction;               /* 0x330: also axis */
    SimdVector unknown_340;             /* 0x340 */
    f32 unknown_350;                    /* 0x350 */
    u8 pad354[0x360 - 0x354];
    SimdVector unknown_360;             /* 0x360 */
    s64 unknown_370;                    /* 0x370 */
    u8 pad378[0x380 - 0x378];
    SimdVector message;                 /* 0x380: also direction, message_direction */
    SimdVector message_position;        /* 0x390 */
    f32 message_strength;               /* 0x3A0 */
    u8 pad3A4[0x3B0 - 0x3A4];
    SimdVector message_key;             /* 0x3B0 */
    s64 message_serial;                 /* 0x3C0 */
    u8 pad3C8[0x3D0 - 0x3C8];
    SimdVector unknown_3D0;             /* 0x3D0 */
    s32 unknown_3E0;                    /* 0x3E0 */
    u8 pad3E4[0x420 - 0x3E4];
    s32 unknown_420;                    /* 0x420 */
    u8 pad424[0x440 - 0x424];
    s32 unknown_440;                    /* 0x440 */
    s32 unknown_444;                    /* 0x444 */
    u8 pad448[0x450 - 0x448];
    void *mover;                        /* 0x450: also horizontal */
    struct Model *mover_body;           /* 0x454: also horizontal_object */
    u8 pad458[0x470 - 0x458];
    SimdVector horizontal_target;       /* 0x470 */
    s32 unknown_480;                    /* 0x480 */
    s32 unknown_484;                    /* 0x484 */
    u8 pad488[0x494 - 0x488];
    f32 mover_unk44;                    /* 0x494 */
    u8 pad498[0x4AC - 0x498];
    s32 mover_mode;                     /* 0x4AC: also mode, horizontal_mode */
    f32 horizontal_elapsed;             /* 0x4B0: also mover_unk60, h_time */
    f32 mover_speed;                    /* 0x4B4: also speed, horizontal_duration */
    b8 active;                          /* 0x4B8: also mover_b68, horizontal_flag */
    b8 enabled;                         /* 0x4B9: also mover_b69, horizontal_active */
    b8 h_extra;                         /* 0x4BA */
    u8 pad4BB[0x4BC - 0x4BB];
    f32 horizontal_progress;            /* 0x4BC: also h_progress */
    s32 unknown_4C0;                    /* 0x4C0 */
    s32 unknown_4C4;                    /* 0x4C4 */
    struct StepState *mover_handler;    /* 0x4C8: also first */
    s32 unknown_4CC;                    /* 0x4CC */
    s32 unknown_4D0;                    /* 0x4D0 */
    void *mover_steps;                  /* 0x4D4: also firstSteps, steps */
    s32 unknown_4D8;                    /* 0x4D8 */
    s32 unknown_4DC;                    /* 0x4DC */
    void *vertical;                     /* 0x4E0: also vertical_base */
    void *vertical_object;              /* 0x4E4 */
    s32 unknown_4E8;                    /* 0x4E8 */
    u8 pad4EC[0x4FC - 0x4EC];
    f32 vertical_duration;              /* 0x4FC: also v_duration */
    u8 pad500[0x508 - 0x500];
    s32 unknown_508;                    /* 0x508 */
    s32 unknown_50C;                    /* 0x50C */
    struct Handler *handler;            /* 0x510: also v_handler */
    void *second;                       /* 0x514: also vertical_state, v_steps */
    s32 unknown_518;                    /* 0x518 */
    s32 unknown_51C;                    /* 0x51C */
    void *tail;                         /* 0x520: also turn */
    u8 pad524[0x528 - 0x524];
    s32 unknown_528;                    /* 0x528 */
    u8 pad52C[0x590 - 0x52C];
    SimdVector side;                    /* 0x590 */
    u8 pad5A0[0x5B0 - 0x5A0];
    s32 unknown_5B0;                    /* 0x5B0 */
    s32 unknown_5B4;                    /* 0x5B4 */
    s32 unknown_5B8;                    /* 0x5B8 */
    void *sideSteps;                    /* 0x5BC: also third */
    s32 unknown_5C0;                    /* 0x5C0 */
    s32 unknown_5C4;                    /* 0x5C4 */
    void *state;                        /* 0x5C8: also slot */
    u8 pad5CC[0x5DC - 0x5CC];
    s32 unknown_5DC;                    /* 0x5DC */
    s32 unknown_5E0;                    /* 0x5E0 */
    void *item;                         /* 0x5E4 */
    void *state_item;                   /* 0x5E8: also slot_f20 */
    s32 state_timer;                    /* 0x5EC: also timer, slot_f24 */
    b8 state_flag;                      /* 0x5F0: also flag, slot_f28 */
    s8 unknown_5F1;                     /* 0x5F1 */
    b8 state_active;                    /* 0x5F2: also playing, slot_f2A */
    u8 pad5F3[0x5F4 - 0x5F3];
    s32 unknown_5F4;                    /* 0x5F4 */
    s32 unknown_5F8;                    /* 0x5F8 */
    struct Handler *action;             /* 0x5FC: also handler, second */
    s32 unknown_600;                    /* 0x600 */
    s32 unknown_604;                    /* 0x604 */
    void *steps;                        /* 0x608: also secondSteps, next */
    s32 unknown_60C;                    /* 0x60C */
    s32 unknown_610;                    /* 0x610 */
    void *timer;                        /* 0x614 */
    u8 pad618[0x61C - 0x618];
    s32 unknown_61C;                    /* 0x61C */
    u8 pad620[0x62C - 0x620];
    s32 unknown_62C;                    /* 0x62C */
    s32 unknown_630;                    /* 0x630 */
    s32 third;                          /* 0x634 */
    void *thirdSteps;                   /* 0x638 */
    s32 unknown_63C;                    /* 0x63C */
    s32 unknown_640;                    /* 0x640 */
    u8 pad644[0x650 - 0x644];
    void *unknown_650;                  /* 0x650 */
    u8 pad654[0x658 - 0x654];
    s32 unknown_658;                    /* 0x658 */
    u8 pad65C[0x680 - 0x65C];
    s32 unknown_680;                    /* 0x680 */
    s32 unknown_684;                    /* 0x684 */
    s32 unknown_688;                    /* 0x688 */
    void *unknown_68C;                  /* 0x68C */
    void *unknown_690;                  /* 0x690: also state */
    s32 unknown_694;                    /* 0x694 */
    u8 pad698[0x6A0 - 0x698];
    void *motion;                       /* 0x6A0 */
    u8 pad6A4[0x6A8 - 0x6A4];
    s32 unknown_6A8;                    /* 0x6A8 */
    u8 pad6AC[0x6F0 - 0x6AC];
    s32 unknown_6F0;                    /* 0x6F0 */
    s32 unknown_6F4;                    /* 0x6F4 */
    struct StepState *current;          /* 0x6F8 */
    void *nextSteps;                    /* 0x6FC */
    s32 unknown_700;                    /* 0x700 */
    s32 unknown_704;                    /* 0x704 */
    void *unknown_708;                  /* 0x708 */
    s32 unknown_70C;                    /* 0x70C */
    u8 pad710[0x71C - 0x710];
    s32 unknown_71C;                    /* 0x71C */
    s32 unknown_720;                    /* 0x720 */
    s32 fourth;                         /* 0x724 */
    void *fourthSteps;                  /* 0x728 */
    s32 unknown_72C;                    /* 0x72C */
    s32 unknown_730;                    /* 0x730 */
    s32 unknown_734;                    /* 0x734 */
    void *unknown_738;                  /* 0x738 */
    f32 unknown_73C;                    /* 0x73C: also state */
    f32 unknown_740;                    /* 0x740 */
    f32 unknown_744;                    /* 0x744 */
    f32 unknown_748;                    /* 0x748 */
    b8 unknown_74C;                     /* 0x74C */
    u8 pad74D[0x750 - 0x74D];
    f32 unknown_750;                    /* 0x750 */
    f32 unknown_754;                    /* 0x754 */
    b8 state_a;                         /* 0x758 */
    b8 state_b;                         /* 0x759 */
    u8 pad75A[0x75C - 0x75A];
    u8 *unknown_75C;                    /* 0x75C */
    b8 unknown_760;                     /* 0x760 */
    u8 pad761[0x764 - 0x761];
    s32 unknown_764;                    /* 0x764 */
    s32 unknown_768;                    /* 0x768 */
    s32 unknown_76C;                    /* 0x76C */
    s32 unknown_770;                    /* 0x770 */
    s32 unknown_774;                    /* 0x774 */
    u8 pad778[0x780 - 0x778];
    SimdVector hit;                     /* 0x780: also target */
    SimdVector track;                   /* 0x790 */
    s32 unknown_7A0;                    /* 0x7A0 */
    char *unknown_7A4;                  /* 0x7A4 */
    s32 mode;                           /* 0x7A8: also type, phase */
    b8 unknown_7AC;                     /* 0x7AC */
    u8 pad7AD[0x7B0 - 0x7AD];
    f32 value;                          /* 0x7B0: also time */
    u8 pad7B4[0x7B8 - 0x7B4];
    f32 unknown_7B8;                    /* 0x7B8 */
    u8 pad7BC[0x7C0 - 0x7BC];
    b8 skip;                            /* 0x7C0 */
    b8 unknown_7C1;                     /* 0x7C1 */
    u8 pad7C2[0x864 - 0x7C2];
    u8 unknown_864;                     /* 0x864 */
    u8 pad865[0x87C - 0x865];
    f32 unknown_87C;                    /* 0x87C */
    u8 pad880[0x8A0 - 0x880];
    void *unknown_8A0;                  /* 0x8A0 */
    s32 unknown_8A4;                    /* 0x8A4 */
    u8 pad8A8[0x8BC - 0x8A8];
    void *unknown_8BC;                  /* 0x8BC */
    u8 pad8C0[0xC74 - 0x8C0];
    u8 unknown_C74;                     /* 0xC74 */
    u8 padC75[0xC80 - 0xC75];
    s32 unknown_C80;                    /* 0xC80 */
    void *unknown_C84;                  /* 0xC84 */
    u8 padC88[0xCC0 - 0xC88];
    s32 unknown_CC0;                    /* 0xCC0 */
    u8 padCC4[0xCCC - 0xCC4];
    s32 unknown_CCC;                    /* 0xCCC */
    s32 unknown_CD0;                    /* 0xCD0 */
    u8 padCD4[0xCE0 - 0xCD4];
    f32 unknown_CE0;                    /* 0xCE0 */
    u8 padCE4[0xD18 - 0xCE4];
    s32 unknown_D18;                    /* 0xD18 */
    u8 padD1C[0xD24 - 0xD1C];
    s32 unknown_D24;                    /* 0xD24 */
    s32 unknown_D28;                    /* 0xD28 */
    u8 padD2C[0xD60 - 0xD2C];
    s16 effects;                        /* 0xD60: also effect, body, body_index */
    s16 body_id;                        /* 0xD62 */
    s16 tip;                            /* 0xD64: also tip_index */
    s16 tip_id;                         /* 0xD66 */
    s16 left;                           /* 0xD68: also left_index */
    s16 left_id;                        /* 0xD6A */
    s16 right;                          /* 0xD6C: also right_index */
    s16 right_id;                       /* 0xD6E */
    SimdVector position;                /* 0xD70: also first */
    SimdVector previous;                /* 0xD80: also second */
    void *unknown_D90;                  /* 0xD90: also state */
    s32 unknown_D94;                    /* 0xD94 */
    void *info;                         /* 0xD98 */
} enemy_Butanko;

#endif
