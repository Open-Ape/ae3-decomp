#ifndef GAME_ENEMIES_ENEMY_CAMERA_H
#define GAME_ENEMIES_ENEMY_CAMERA_H

#include "game/types.h"

struct Anim;
struct Body;
struct Handler;
struct Model;
struct Param;
struct StepState;

/* Table of virtual functions: enemy_Camera_vtable. */
typedef struct enemy_Camera {
    const void *vtable;                 /* 0x00 */
    s32 unknown_4;                      /* 0x04 */
    s32 unknown_8;                      /* 0x08 */
    s32 unknown_C;                      /* 0x0C */
    s32 unknown_10;                     /* 0x10 */
    s32 unknown_14;                     /* 0x14 */
    struct Param *param;                /* 0x18 */
    struct Body *body;                  /* 0x1C */
    s32 unknown_20;                     /* 0x20 */
    u8 pad24[0x60 - 0x24];
    SimdVector unknown_60;              /* 0x60 */
    u8 pad70[0x80 - 0x70];
    SimdVector unknown_80;              /* 0x80 */
    struct Anim *table;                 /* 0x90: also model */
    s32 unknown_94;                     /* 0x94 */
    u8 pad98[0x330 - 0x98];
    SimdVector unknown_330;             /* 0x330 */
    SimdVector unknown_340;             /* 0x340 */
    f32 unknown_350;                    /* 0x350 */
    u8 pad354[0x360 - 0x354];
    SimdVector unknown_360;             /* 0x360 */
    s64 unknown_370;                    /* 0x370 */
    u8 pad378[0x3F0 - 0x378];
    s32 unknown_3F0;                    /* 0x3F0 */
    s32 unknown_3F4;                    /* 0x3F4 */
    u8 pad3F8[0x400 - 0x3F8];
    void *mover;                        /* 0x400: also fade */
    struct Model *mover_body;           /* 0x404 */
    u8 pad408[0x430 - 0x408];
    s32 unknown_430;                    /* 0x430 */
    s32 unknown_434;                    /* 0x434 */
    u8 pad438[0x45C - 0x438];
    s32 fadeMode;                       /* 0x45C: also mover_mode */
    f32 fadeTime;                       /* 0x460 */
    f32 fadeRate;                       /* 0x464: also mover_speed */
    u8 fadeDone;                        /* 0x468: also mover_b68 */
    b8 fadeFlag;                        /* 0x469: also mover_b69 */
    u8 unknown_46A;                     /* 0x46A */
    u8 pad46B[0x46C - 0x46B];
    f32 fadeValue;                      /* 0x46C */
    s32 unknown_470;                    /* 0x470 */
    s32 unknown_474;                    /* 0x474 */
    struct StepState *firstTime;        /* 0x478: also mover_handler */
    s32 unknown_47C;                    /* 0x47C */
    s32 unknown_480;                    /* 0x480 */
    void *first;                        /* 0x484: also a484, mover_steps */
    s32 unknown_488;                    /* 0x488 */
    s32 unknown_48C;                    /* 0x48C */
    void *unknown_490;                  /* 0x490 */
    u8 pad494[0x498 - 0x494];
    s32 unknown_498;                    /* 0x498 */
    u8 pad49C[0x4B8 - 0x49C];
    s32 unknown_4B8;                    /* 0x4B8 */
    s32 unknown_4BC;                    /* 0x4BC */
    s32 unknown_4C0;                    /* 0x4C0 */
    void *second;                       /* 0x4C4 */
    s32 unknown_4C8;                    /* 0x4C8 */
    s32 unknown_4CC;                    /* 0x4CC */
    void *unknown_4D0;                  /* 0x4D0 */
    u8 pad4D4[0x4D8 - 0x4D4];
    s32 unknown_4D8;                    /* 0x4D8 */
    u8 pad4DC[0x560 - 0x4DC];
    s32 unknown_560;                    /* 0x560 */
    s32 unknown_564;                    /* 0x564 */
    s32 unknown_568;                    /* 0x568 */
    void *third;                        /* 0x56C */
    s32 unknown_570;                    /* 0x570 */
    s32 unknown_574;                    /* 0x574 */
    void *clip;                         /* 0x578 */
    u8 pad57C[0x58C - 0x57C];
    s32 unknown_58C;                    /* 0x58C */
    s32 unknown_590;                    /* 0x590 */
    u8 pad594[0x598 - 0x594];
    s32 clip_id;                        /* 0x598 */
    s32 clip_frame;                     /* 0x59C */
    s8 clip_done;                       /* 0x5A0 */
    s8 unknown_5A1;                     /* 0x5A1 */
    s8 clip_loop;                       /* 0x5A2 */
    u8 pad5A3[0x5A4 - 0x5A3];
    s32 unknown_5A4;                    /* 0x5A4 */
    s32 unknown_5A8;                    /* 0x5A8 */
    s32 clip_time;                      /* 0x5AC */
    s32 unknown_5B0;                    /* 0x5B0 */
    s32 unknown_5B4;                    /* 0x5B4 */
    void *a5B8;                         /* 0x5B8: also clip_state */
    s32 unknown_5BC;                    /* 0x5BC */
    s32 unknown_5C0;                    /* 0x5C0 */
    void *timer;                        /* 0x5C4 */
    u8 pad5C8[0x5CC - 0x5C8];
    s32 unknown_5CC;                    /* 0x5CC */
    u8 pad5D0[0x5DC - 0x5D0];
    s32 unknown_5DC;                    /* 0x5DC */
    s32 unknown_5E0;                    /* 0x5E0 */
    struct Handler *handler;            /* 0x5E4 */
    void *unknown_5E8;                  /* 0x5E8: also third */
    s32 unknown_5EC;                    /* 0x5EC */
    s32 unknown_5F0;                    /* 0x5F0 */
    void *unknown_5F4;                  /* 0x5F4 */
    s32 unknown_5F8;                    /* 0x5F8 */
    u8 pad5FC[0x608 - 0x5FC];
    s32 unknown_608;                    /* 0x608 */
    s32 unknown_60C;                    /* 0x60C */
    s32 unknown_610;                    /* 0x610 */
    void *unknown_614;                  /* 0x614 */
    s32 unknown_618;                    /* 0x618 */
    s32 unknown_61C;                    /* 0x61C */
    s32 unknown_620;                    /* 0x620 */
    void *unknown_624;                  /* 0x624 */
    f32 angle;                          /* 0x628: also state */
    f32 unknown_62C;                    /* 0x62C */
    f32 unknown_630;                    /* 0x630 */
    f32 unknown_634;                    /* 0x634 */
    b8 flag;                            /* 0x638 */
    u8 pad639[0x63C - 0x639];
    f32 unknown_63C;                    /* 0x63C */
    f32 unknown_640;                    /* 0x640 */
    s8 state_flag;                      /* 0x644 */
    s8 state_active;                    /* 0x645 */
    u8 pad646[0x648 - 0x646];
    u8 *current;                        /* 0x648 */
    b8 active;                          /* 0x64C */
    u8 pad64D[0x650 - 0x64D];
    s32 unknown_650;                    /* 0x650 */
    s32 unknown_654;                    /* 0x654 */
    s32 steps;                          /* 0x658 */
    s32 unknown_65C;                    /* 0x65C */
    s32 unknown_660;                    /* 0x660 */
    s32 unknown_664;                    /* 0x664 */
    f32 unknown_668;                    /* 0x668 */
    f32 unknown_66C;                    /* 0x66C */
    u8 pad670[0x6F0 - 0x670];
    SimdVector unknown_6F0;             /* 0x6F0 */
    SimdVector unknown_700;             /* 0x700 */
    SimdVector unknown_710;             /* 0x710 */
    SimdVector unknown_720;             /* 0x720 */
    u8 unknown_730;                     /* 0x730 */
    u8 pad731[0x734 - 0x731];
    f32 unknown_734;                    /* 0x734 */
    f32 unknown_738;                    /* 0x738 */
    u8 pad73C[0x740 - 0x73C];
    s32 unknown_740;                    /* 0x740 */
    u8 pad744[0x748 - 0x744];
    s32 unknown_748;                    /* 0x748 */
    f32 unknown_74C;                    /* 0x74C */
    s32 unknown_750;                    /* 0x750 */
    s32 unknown_754;                    /* 0x754 */
    void *origin;                       /* 0x758: also origin_ptr */
    s32 origin_generation;              /* 0x75C */
    void *target;                       /* 0x760: also target_ptr */
    s32 target_generation;              /* 0x764 */
    u8 pad768[0x770 - 0x768];
    SimdVector unknown_770;             /* 0x770 */
    s32 unknown_780;                    /* 0x780 */
    u8 pad784[0x790 - 0x784];
    SimdVector unknown_790;             /* 0x790 */
    SimdVector unknown_7A0;             /* 0x7A0 */
    SimdVector unknown_7B0;             /* 0x7B0 */
    SimdVector unknown_7C0;             /* 0x7C0 */
    u8 pad7D0[0x7D4 - 0x7D0];
    s32 unknown_7D4;                    /* 0x7D4 */
    f32 unknown_7D8;                    /* 0x7D8 */
    f32 unknown_7DC;                    /* 0x7DC */
    f32 delay;                          /* 0x7E0: also timer */
    f32 elapsed;                        /* 0x7E4 */
    f32 unknown_7E8;                    /* 0x7E8: also timer */
    s8 unknown_7EC;                     /* 0x7EC */
    u8 pad7ED[0x89C - 0x7ED];
    f32 unknown_89C;                    /* 0x89C */
    u8 pad8A0[0x8F0 - 0x8A0];
    s32 unknown_8F0;                    /* 0x8F0 */
    u8 pad8F4[0x8FC - 0x8F4];
    s32 unknown_8FC;                    /* 0x8FC */
    s32 unknown_900;                    /* 0x900 */
    u8 pad904[0x910 - 0x904];
    f32 unknown_910;                    /* 0x910 */
    u8 pad914[0x948 - 0x914];
    s32 unknown_948;                    /* 0x948 */
    u8 pad94C[0x954 - 0x94C];
    s32 unknown_954;                    /* 0x954 */
    s32 unknown_958;                    /* 0x958 */
    u8 pad95C[0x970 - 0x95C];
    s16 unknown_970;                    /* 0x970 */
    s16 unknown_972;                    /* 0x972 */
    s32 handle;                         /* 0x974 */
    u8 pad978[0x980 - 0x978];
    SimdVector position;                /* 0x980 */
    SimdVector previous;                /* 0x990 */
    void *state;                        /* 0x9A0 */
} enemy_Camera;

#endif
