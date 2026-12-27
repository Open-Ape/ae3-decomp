#ifndef GAME_ENEMIES_SHIELD_ROBOT_H
#define GAME_ENEMIES_SHIELD_ROBOT_H

#include "game/types.h"

struct Anim;
struct Handler;
struct Model;
struct Param;
struct StepState;

/* Table of virtual functions: ShieldRobot_vtable. */
typedef struct ShieldRobot {
    const void *vtable;                 /* 0x00 */
    void *parent;                       /* 0x04 */
    s32 unknown_8;                      /* 0x08 */
    struct Param *param;                /* 0x0C: also params */
    struct Model *model;                /* 0x10: also body */
    s32 index;                          /* 0x14 */
    u8 pad18[0x20 - 0x18];
    SimdVector transform[4];            /* 0x20: also transform_row */
    SimdVector scale;                   /* 0x60 */
    struct Anim *table;                 /* 0x70: also anim */
    s32 unknown_74;                     /* 0x74 */
    u8 pad78[0x310 - 0x78];
    SimdVector direction;               /* 0x310 */
    SimdVector unknown_320;             /* 0x320 */
    f32 step;                           /* 0x330 */
    u8 pad334[0x340 - 0x334];
    SimdVector unknown_340;             /* 0x340 */
    s64 unknown_350;                    /* 0x350 */
    u8 pad358[0x3BC - 0x358];
    b8 flag;                            /* 0x3BC */
    u8 pad3BD[0x3D0 - 0x3BD];
    s32 unknown_3D0;                    /* 0x3D0 */
    s32 unknown_3D4;                    /* 0x3D4 */
    u8 pad3D8[0x3E0 - 0x3D8];
    void *mover;                        /* 0x3E0 */
    struct Model *mover_body;           /* 0x3E4: also body */
    u8 pad3E8[0x410 - 0x3E8];
    s32 unknown_410;                    /* 0x410 */
    s32 unknown_414;                    /* 0x414 */
    u8 pad418[0x424 - 0x418];
    f32 value;                          /* 0x424: also mover_unk44 */
    u8 pad428[0x43C - 0x428];
    s32 mover_mode;                     /* 0x43C: also mode */
    f32 mover_unk60;                    /* 0x440 */
    f32 mover_speed;                    /* 0x444: also speed */
    b8 mover_flag;                      /* 0x448: also flag, mover_b68 */
    b8 enabled;                         /* 0x449: also mover_b69, mover_enabled */
    b8 idle;                            /* 0x44A: also flag */
    u8 pad44B[0x450 - 0x44B];
    s32 unknown_450;                    /* 0x450 */
    s32 unknown_454;                    /* 0x454 */
    struct Handler *mover_handler;      /* 0x458: also handler, first */
    s32 unknown_45C;                    /* 0x45C */
    s32 unknown_460;                    /* 0x460 */
    struct Handler *mover_steps;        /* 0x464: also part464, steps, firstSteps */
    void *part464_state;                /* 0x468 */
    s32 unknown_46C;                    /* 0x46C */
    void *unknown_470;                  /* 0x470 */
    u8 pad474[0x4A0 - 0x474];
    s32 unknown_4A0;                    /* 0x4A0 */
    s32 unknown_4A4;                    /* 0x4A4 */
    u8 pad4A8[0x4E0 - 0x4A8];
    s32 unknown_4E0;                    /* 0x4E0 */
    s32 unknown_4E4;                    /* 0x4E4 */
    s32 unknown_4E8;                    /* 0x4E8 */
    s32 unknown_4EC;                    /* 0x4EC */
    s32 unknown_4F0;                    /* 0x4F0 */
    void *unknown_4F4;                  /* 0x4F4 */
    s32 unknown_4F8;                    /* 0x4F8 */
    s32 unknown_4FC;                    /* 0x4FC */
    void *state;                        /* 0x500: also slot */
    u8 pad504[0x514 - 0x504];
    s32 unknown_514;                    /* 0x514 */
    s32 unknown_518;                    /* 0x518 */
    u8 pad51C[0x520 - 0x51C];
    void *state_item;                   /* 0x520: also slot_item */
    s32 state_timer;                    /* 0x524: also slot_timer */
    b8 state_flag;                      /* 0x528: also slot_flag */
    s8 unknown_529;                     /* 0x529 */
    b8 state_active;                    /* 0x52A: also slot_active */
    u8 pad52B[0x52C - 0x52B];
    s32 unknown_52C;                    /* 0x52C */
    s32 unknown_530;                    /* 0x530 */
    struct Handler *handler;            /* 0x534: also second */
    s32 unknown_538;                    /* 0x538 */
    s32 unknown_53C;                    /* 0x53C */
    struct Handler *secondSteps;        /* 0x540: also part540, steps, part540_handler */
    void *part540_state;                /* 0x544 */
    s32 unknown_548;                    /* 0x548 */
    void *timer;                        /* 0x54C */
    u8 pad550[0x554 - 0x550];
    s32 unknown_554;                    /* 0x554 */
    u8 pad558[0x564 - 0x558];
    s32 unknown_564;                    /* 0x564 */
    s32 unknown_568;                    /* 0x568 */
    s32 third;                          /* 0x56C */
    struct Handler *thirdSteps;         /* 0x570: also part570, part570_handler */
    void *part570_state;                /* 0x574 */
    s32 unknown_578;                    /* 0x578 */
    u8 pad57C[0x580 - 0x57C];
    void *motion;                       /* 0x580 */
    u8 pad584[0x588 - 0x584];
    s32 unknown_588;                    /* 0x588 */
    u8 pad58C[0x5D0 - 0x58C];
    s32 unknown_5D0;                    /* 0x5D0 */
    s32 unknown_5D4;                    /* 0x5D4 */
    struct StepState *current;          /* 0x5D8 */
    struct Handler *nextSteps;          /* 0x5DC: also part5DC, part5DC_handler */
    void *part5DC_state;                /* 0x5E0 */
    s32 unknown_5E4;                    /* 0x5E4 */
    void *unknown_5E8;                  /* 0x5E8 */
    s32 unknown_5EC;                    /* 0x5EC */
    f32 unknown_5F0;                    /* 0x5F0 */
    f32 unknown_5F4;                    /* 0x5F4 */
    s32 unknown_5F8;                    /* 0x5F8 */
    s32 unknown_5FC;                    /* 0x5FC */
    s32 unknown_600;                    /* 0x600 */
    s32 fourth;                         /* 0x604 */
    void *fourthSteps;                  /* 0x608 */
    s32 unknown_60C;                    /* 0x60C */
    s32 unknown_610;                    /* 0x610 */
    s32 unknown_614;                    /* 0x614 */
    s32 unknown_618;                    /* 0x618 */
    u8 pad61C[0x628 - 0x61C];
    struct Handler *initialSteps;       /* 0x628: also part628, part628_handler */
    void *part628_state;                /* 0x62C */
    s32 unknown_630;                    /* 0x630 */
    s32 unknown_634;                    /* 0x634 */
    s32 unknown_638;                    /* 0x638 */
    u8 pad63C[0x640 - 0x63C];
    struct Handler *part640;            /* 0x640: also part640_handler */
    void *part640_state;                /* 0x644 */
    s32 unknown_648;                    /* 0x648 */
    s32 unknown_64C;                    /* 0x64C */
    void *unknown_650;                  /* 0x650 */
    f32 angle;                          /* 0x654 */
    f32 unknown_658;                    /* 0x658 */
    f32 unknown_65C;                    /* 0x65C */
    f32 unknown_660;                    /* 0x660 */
    b8 unknown_664;                     /* 0x664: also flag, state */
    u8 pad665[0x668 - 0x665];
    f32 unknown_668;                    /* 0x668 */
    f32 unknown_66C;                    /* 0x66C */
    b8 unknown_670;                     /* 0x670 */
    b8 unknown_671;                     /* 0x671 */
    u8 pad672[0x674 - 0x672];
    u8 *unknown_674;                    /* 0x674: also current */
    b8 active;                          /* 0x678 */
    u8 pad679[0x67C - 0x679];
    s32 next;                           /* 0x67C */
    s32 unknown_680;                    /* 0x680 */
    s32 steps;                          /* 0x684 */
    s32 unknown_688;                    /* 0x688 */
    void *tracker;                      /* 0x68C */
    u8 pad690[0x6A0 - 0x690];
    SimdVector hit;                     /* 0x6A0: also target */
    s32 unknown_6B0;                    /* 0x6B0 */
    char *unknown_6B4;                  /* 0x6B4 */
    f32 farTime;                        /* 0x6B8 */
    f32 nearTime;                       /* 0x6BC */
    f32 remaining;                      /* 0x6C0 */
    f32 unknown_6C4;                    /* 0x6C4: also timer */
    s8 unknown_6C8;                     /* 0x6C8 */
    u8 pad6C9[0x6CC - 0x6C9];
    f32 substate;                       /* 0x6CC: also speed, mode */
    f32 leftAngle;                      /* 0x6D0: also angle */
    u8 pad6D4[0x6D8 - 0x6D4];
    s32 left;                           /* 0x6D8 */
    f32 rightAngle;                     /* 0x6DC: also offset */
    s32 right;                          /* 0x6E0 */
    f32 target;                         /* 0x6E4: also turn */
    u8 pad6E8[0x6F0 - 0x6E8];
    SimdVector leftMatrix[4];           /* 0x6F0: also leftMatrix_row */
    SimdVector inverse[4];              /* 0x730: also inverse_row */
    SimdVector rightMatrix[4];          /* 0x770: also rightMatrix_row */
    u8 pad7B0[0x85C - 0x7B0];
    f32 component_value;                /* 0x85C */
    u8 pad860[0x8B0 - 0x860];
    u8 entries[8];                      /* 0x8B0 */
    u8 pad8B8[0x8BC - 0x8B8];
    s32 selected;                       /* 0x8BC */
    s32 slot;                           /* 0x8C0 */
    u8 pad8C4[0x8D0 - 0x8C4];
    f32 first_input;                    /* 0x8D0 */
    u8 pad8D4[0x8E0 - 0x8D4];
    struct Handler *part8E0;            /* 0x8E0: also effect, link, part8E0_handler */
    void *part8E0_state;                /* 0x8E4 */
    u8 pad8E8[0x8FC - 0x8E8];
    struct Model *attachment;           /* 0x8FC */
    u8 pad900[0xCC0 - 0x900];
    s32 unknown_CC0;                    /* 0xCC0 */
    void *unknown_CC4;                  /* 0xCC4 */
    u8 padCC8[0xCD0 - 0xCC8];
    s32 handle;                         /* 0xCD0: also trail */
    s32 unknown_CD4;                    /* 0xCD4 */
} ShieldRobot;

#endif
