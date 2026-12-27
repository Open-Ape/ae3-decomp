#ifndef GAME_ENEMIES_ENEMY_THIEF_H
#define GAME_ENEMIES_ENEMY_THIEF_H

#include "game/types.h"

struct Anim;
struct Body;
struct Handler;
struct Param;
struct StepState;

/* Table of virtual functions: enemy_Thief_vtable. */
typedef struct enemy_Thief {
    const void *vtable;                 /* 0x00 */
    void *owner;                        /* 0x04 */
    s32 unknown_8;                      /* 0x08 */
    s32 unknown_C;                      /* 0x0C */
    s32 unknown_10;                     /* 0x10 */
    s32 unknown_14;                     /* 0x14 */
    s32 unknown_18;                     /* 0x18 */
    void *unknown_1C;                   /* 0x1C */
    u8 pad20[0x24 - 0x20];
    s32 unknown_24;                     /* 0x24 */
    struct Param *param;                /* 0x28: also cfg, params */
    struct Body *body;                  /* 0x2C: also model, frame, object */
    s32 unknown_30;                     /* 0x30 */
    u8 pad34[0x90 - 0x34];
    SimdVector unknown_90;              /* 0x90 */
    struct Anim *table;                 /* 0xA0: also anim, res */
    s32 unknown_A4;                     /* 0xA4 */
    u8 padA8[0x340 - 0xA8];
    SimdVector direction;               /* 0x340 */
    SimdVector unknown_350;             /* 0x350 */
    f32 unknown_360;                    /* 0x360 */
    u8 pad364[0x370 - 0x364];
    SimdVector unknown_370;             /* 0x370 */
    s64 unknown_380;                    /* 0x380 */
    u8 pad388[0x390 - 0x388];
    void *target;                       /* 0x390 */
    u8 pad394[0x3FC - 0x394];
    b8 flag;                            /* 0x3FC */
    u8 pad3FD[0x410 - 0x3FD];
    s32 unknown_410;                    /* 0x410 */
    s32 unknown_414;                    /* 0x414 */
    u8 pad418[0x420 - 0x418];
    void *mover;                        /* 0x420: also horizontal, horizontal_base */
    struct Body *mover_body;            /* 0x424: also horizontal_object */
    u8 pad428[0x440 - 0x428];
    SimdVector horizontal_target;       /* 0x440 */
    s32 unknown_450;                    /* 0x450 */
    s32 unknown_454;                    /* 0x454 */
    u8 pad458[0x464 - 0x458];
    f32 mover_unk44;                    /* 0x464 */
    u8 pad468[0x47C - 0x468];
    s32 mover_mode;                     /* 0x47C: also mode, horizontal_mode, h_mode */
    f32 horizontal_elapsed;             /* 0x480: also h_time, mover_unk60 */
    f32 mover_speed;                    /* 0x484: also horizontal_duration, h_duration */
    b8 active;                          /* 0x488: also mover_b68, horizontal_flag, h_flag */
    b8 enabled;                         /* 0x489: also mover_b69, horizontal_active, h_enabled */
    u8 pad48A[0x48C - 0x48A];
    f32 horizontal_progress;            /* 0x48C: also h_progress */
    s32 unknown_490;                    /* 0x490 */
    s32 unknown_494;                    /* 0x494 */
    struct Handler *mover_handler;      /* 0x498: also first, handler */
    s32 unknown_49C;                    /* 0x49C */
    s32 unknown_4A0;                    /* 0x4A0 */
    void *mover_steps;                  /* 0x4A4: also firstSteps, steps, horizontal_state */
    s32 unknown_4A8;                    /* 0x4A8 */
    s32 unknown_4AC;                    /* 0x4AC */
    void *vertical;                     /* 0x4B0: also vertical_base */
    void *vertical_object;              /* 0x4B4 */
    s32 unknown_4B8;                    /* 0x4B8 */
    u8 pad4BC[0x4CC - 0x4BC];
    f32 vertical_duration;              /* 0x4CC: also v_duration */
    u8 pad4D0[0x4D8 - 0x4D0];
    s32 unknown_4D8;                    /* 0x4D8 */
    s32 unknown_4DC;                    /* 0x4DC */
    struct Handler *handler;            /* 0x4E0: also v_handler */
    void *vertical_state;               /* 0x4E4: also v_steps */
    s32 unknown_4E8;                    /* 0x4E8 */
    s32 unknown_4EC;                    /* 0x4EC */
    void *tail;                         /* 0x4F0 */
    u8 pad4F4[0x4F8 - 0x4F4];
    s32 unknown_4F8;                    /* 0x4F8 */
    u8 pad4FC[0x580 - 0x4FC];
    s32 unknown_580;                    /* 0x580 */
    s32 unknown_584;                    /* 0x584 */
    s32 unknown_588;                    /* 0x588 */
    void *unknown_58C;                  /* 0x58C */
    s32 unknown_590;                    /* 0x590 */
    s32 unknown_594;                    /* 0x594 */
    void *state;                        /* 0x598: also slot */
    u8 pad59C[0x5AC - 0x59C];
    s32 unknown_5AC;                    /* 0x5AC */
    s32 unknown_5B0;                    /* 0x5B0 */
    s32 unknown_5B4;                    /* 0x5B4 */
    void *state_item;                   /* 0x5B8: also slot_f20 */
    s32 state_timer;                    /* 0x5BC: also slot_f24 */
    b8 state_flag;                      /* 0x5C0: also slot_f28 */
    s8 unknown_5C1;                     /* 0x5C1 */
    b8 state_active;                    /* 0x5C2: also slot_f2A */
    u8 pad5C3[0x5C4 - 0x5C3];
    s32 unknown_5C4;                    /* 0x5C4 */
    s32 unknown_5C8;                    /* 0x5C8 */
    struct Handler *second;             /* 0x5CC: also handler, action */
    s32 unknown_5D0;                    /* 0x5D0 */
    s32 unknown_5D4;                    /* 0x5D4 */
    void *steps;                        /* 0x5D8: also secondSteps, next */
    s32 unknown_5DC;                    /* 0x5DC */
    s32 unknown_5E0;                    /* 0x5E0 */
    void *timer;                        /* 0x5E4 */
    u8 pad5E8[0x5EC - 0x5E8];
    s32 unknown_5EC;                    /* 0x5EC */
    u8 pad5F0[0x5FC - 0x5F0];
    s32 unknown_5FC;                    /* 0x5FC */
    s32 unknown_600;                    /* 0x600 */
    s32 third;                          /* 0x604 */
    void *thirdSteps;                   /* 0x608 */
    s32 unknown_60C;                    /* 0x60C */
    s32 unknown_610;                    /* 0x610 */
    u8 pad614[0x620 - 0x614];
    void *motion;                       /* 0x620 */
    u8 pad624[0x628 - 0x624];
    s32 unknown_628;                    /* 0x628 */
    u8 pad62C[0x670 - 0x62C];
    s32 unknown_670;                    /* 0x670 */
    s32 unknown_674;                    /* 0x674 */
    struct StepState *current;          /* 0x678 */
    void *nextSteps;                    /* 0x67C */
    s32 unknown_680;                    /* 0x680 */
    s32 unknown_684;                    /* 0x684 */
    void *unknown_688;                  /* 0x688 */
    s32 unknown_68C;                    /* 0x68C */
    f32 start;                          /* 0x690 */
    f32 end;                            /* 0x694 */
    s32 value;                          /* 0x698 */
    s32 unknown_69C;                    /* 0x69C */
    s32 unknown_6A0;                    /* 0x6A0 */
    struct StepState *fourth;           /* 0x6A4: also stage */
    void *fourthSteps;                  /* 0x6A8: also stageSteps */
    s32 unknown_6AC;                    /* 0x6AC */
    s32 unknown_6B0;                    /* 0x6B0 */
    s32 unknown_6B4;                    /* 0x6B4 */
    void *unknown_6B8;                  /* 0x6B8 */
    f32 angle;                          /* 0x6BC: also state, sub */
    f32 unknown_6C0;                    /* 0x6C0 */
    f32 unknown_6C4;                    /* 0x6C4 */
    f32 unknown_6C8;                    /* 0x6C8 */
    b8 unknown_6CC;                     /* 0x6CC: also flag */
    u8 pad6CD[0x6D0 - 0x6CD];
    f32 unknown_6D0;                    /* 0x6D0 */
    f32 unknown_6D4;                    /* 0x6D4 */
    b8 state_a;                         /* 0x6D8 */
    b8 state_b;                         /* 0x6D9 */
    u8 pad6DA[0x6DC - 0x6DA];
    void *unknown_6DC;                  /* 0x6DC: also current */
    b8 unknown_6E0;                     /* 0x6E0: also active */
    u8 pad6E1[0x6E4 - 0x6E1];
    s32 unknown_6E4;                    /* 0x6E4: also steps */
    s32 unknown_6E8;                    /* 0x6E8 */
    s32 unknown_6EC;                    /* 0x6EC: also steps */
    s32 unknown_6F0;                    /* 0x6F0 */
    void *source;                       /* 0x6F4: also track */
    u8 pad6F8[0x700 - 0x6F8];
    SimdVector hit;                     /* 0x700: also target */
    SimdVector track;                   /* 0x710 */
    SimdVector center;                  /* 0x720 */
    s32 unknown_730;                    /* 0x730 */
    char *unknown_734;                  /* 0x734 */
    s32 kind;                           /* 0x738 */
    b8 unknown_73C;                     /* 0x73C */
    u8 pad73D[0x740 - 0x73D];
    s32 unknown_740;                    /* 0x740 */
    u8 pad744[0x748 - 0x744];
    f32 unknown_748;                    /* 0x748 */
    f32 distance;                       /* 0x74C */
    b8 unknown_750;                     /* 0x750: also active */
    b8 unknown_751;                     /* 0x751: also flag */
    u8 pad752[0x754 - 0x752];
    s32 count;                          /* 0x754 */
    s32 extra;                          /* 0x758 */
    u8 pad75C[0x80C - 0x75C];
    f32 unknown_80C;                    /* 0x80C */
    u8 pad810[0x860 - 0x810];
    s32 unknown_860;                    /* 0x860 */
    u8 pad864[0x86C - 0x864];
    s32 unknown_86C;                    /* 0x86C */
    s32 unknown_870;                    /* 0x870 */
    u8 pad874[0x880 - 0x874];
    f32 unknown_880;                    /* 0x880 */
    u8 pad884[0x8B8 - 0x884];
    s32 unknown_8B8;                    /* 0x8B8 */
    u8 pad8BC[0x8C4 - 0x8BC];
    s32 unknown_8C4;                    /* 0x8C4 */
    s32 unknown_8C8;                    /* 0x8C8 */
    u8 pad8CC[0x900 - 0x8CC];
    s32 handle;                         /* 0x900 */
    s16 effect;                         /* 0x904 */
    s16 unknown_906;                    /* 0x906 */
} enemy_Thief;

#endif
