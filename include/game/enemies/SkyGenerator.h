#ifndef GAME_ENEMIES_SKY_GENERATOR_H
#define GAME_ENEMIES_SKY_GENERATOR_H

#include "game/types.h"

struct Callback;
struct Handler;
struct Model;

/* Table of virtual functions: SkyGenerator_vtable. */
typedef struct SkyGenerator {
    const void *vtable;                 /* 0x00 */
    s32 id;                             /* 0x04 */
    u8 pad08[0xC - 0x8];
    s32 unknown_C;                      /* 0x0C */
    s32 unknown_10;                     /* 0x10 */
    struct Model *model;                /* 0x14: also owner, resource */
    void *table;                        /* 0x18: also skip, first */
    void *second;                       /* 0x1C */
    u8 pad20[0x2B0 - 0x20];
    SimdVector unknown_2B0;             /* 0x2B0 */
    SimdVector unknown_2C0;             /* 0x2C0 */
    f32 unknown_2D0;                    /* 0x2D0 */
    u8 pad2D4[0x2E0 - 0x2D4];
    SimdVector unknown_2E0;             /* 0x2E0 */
    s64 unknown_2F0;                    /* 0x2F0 */
    u8 pad2F8[0x370 - 0x2F8];
    void *unknown_370;                  /* 0x370 */
    u8 pad374[0x3A0 - 0x374];
    s32 unknown_3A0;                    /* 0x3A0 */
    s32 unknown_3A4;                    /* 0x3A4 */
    u8 pad3A8[0x3E0 - 0x3A8];
    s32 unknown_3E0;                    /* 0x3E0 */
    void *unknown_3E4;                  /* 0x3E4 */
    s32 unknown_3E8;                    /* 0x3E8 */
    s32 unknown_3EC;                    /* 0x3EC */
    void *unknown_3F0;                  /* 0x3F0 */
    struct Handler *part3F4;            /* 0x3F4: also part3F4_handler */
    s32 unknown_3F8;                    /* 0x3F8 */
    s32 unknown_3FC;                    /* 0x3FC */
    void *state;                        /* 0x400 */
    u8 pad404[0x414 - 0x404];
    s32 unknown_414;                    /* 0x414 */
    s32 unknown_418;                    /* 0x418 */
    u8 pad41C[0x420 - 0x41C];
    void *state_item;                   /* 0x420 */
    s32 state_timer;                    /* 0x424 */
    u8 state_flag;                      /* 0x428 */
    s8 unknown_429;                     /* 0x429 */
    u8 state_active;                    /* 0x42A */
    u8 pad42B[0x42C - 0x42B];
    s32 unknown_42C;                    /* 0x42C */
    void *unknown_430;                  /* 0x430 */
    struct Handler *handler;            /* 0x434 */
    s32 unknown_438;                    /* 0x438 */
    void *unknown_43C;                  /* 0x43C */
    struct Handler *steps;              /* 0x440: also part440, part440_handler */
    s32 unknown_444;                    /* 0x444 */
    s32 unknown_448;                    /* 0x448 */
    void *unknown_44C;                  /* 0x44C */
    u8 pad450[0x454 - 0x450];
    s32 unknown_454;                    /* 0x454 */
    u8 pad458[0x464 - 0x458];
    s32 unknown_464;                    /* 0x464 */
    void *unknown_468;                  /* 0x468 */
    s32 unknown_46C;                    /* 0x46C */
    struct Handler *part470;            /* 0x470: also part470_handler */
    s32 unknown_474;                    /* 0x474 */
    s32 unknown_478;                    /* 0x478 */
    void *unknown_47C;                  /* 0x47C */
    s32 unknown_480;                    /* 0x480 */
    f32 unknown_484;                    /* 0x484 */
    f32 unknown_488;                    /* 0x488 */
    s32 unknown_48C;                    /* 0x48C */
    s32 unknown_490;                    /* 0x490 */
    void *unknown_494;                  /* 0x494 */
    void *unknown_498;                  /* 0x498 */
    struct Callback *step;              /* 0x49C: also step_handler */
    s32 unknown_4A0;                    /* 0x4A0 */
    s32 unknown_4A4;                    /* 0x4A4 */
    s32 unknown_4A8;                    /* 0x4A8 */
    void *unknown_4AC;                  /* 0x4AC */
    void *link;                         /* 0x4B0 */
    u8 pad4B4[0x4D0 - 0x4B4];
    f32 timer;                          /* 0x4D0 */
    u8 pad4D4[0x4E0 - 0x4D4];
    u8 components[416];                 /* 0x4E0 */
    u8 pad680[0x6B0 - 0x680];
    s32 unknown_6B0;                    /* 0x6B0 */
    u8 pad6B4[0x6BC - 0x6B4];
    s32 selected0;                      /* 0x6BC */
    s32 slot0;                          /* 0x6C0 */
    u8 pad6C4[0x6D0 - 0x6C4];
    f32 first_input;                    /* 0x6D0 */
    u8 pad6D4[0x708 - 0x6D4];
    s32 unknown_708;                    /* 0x708 */
    u8 pad70C[0x714 - 0x70C];
    s32 selected1;                      /* 0x714 */
    s32 slot1;                          /* 0x718 */
    u8 pad71C[0x728 - 0x71C];
    f32 second_input;                   /* 0x728 */
    u8 pad72C[0x760 - 0x72C];
    s32 unknown_760;                    /* 0x760 */
    u8 pad764[0x76C - 0x764];
    s32 selected2;                      /* 0x76C */
    s32 slot2;                          /* 0x770 */
    u8 pad774[0x780 - 0x774];
    f32 third_input;                    /* 0x780 */
    u8 pad784[0x788 - 0x784];
    s32 unknown_788;                    /* 0x788 */
    s32 unknown_78C;                    /* 0x78C */
    s32 unknown_790;                    /* 0x790 */
    u8 pad794[0x798 - 0x794];
    s8 unknown_798;                     /* 0x798 */
    u8 pad799[0x79C - 0x799];
    s32 unknown_79C;                    /* 0x79C */
    s32 unknown_7A0;                    /* 0x7A0 */
    s8 unknown_7A4;                     /* 0x7A4 */
    s8 unknown_7A5;                     /* 0x7A5 */
    u8 pad7A6[0x7A8 - 0x7A6];
    void *unknown_7A8;                  /* 0x7A8 */
    s8 unknown_7AC;                     /* 0x7AC */
    u8 pad7AD[0x7B0 - 0x7AD];
    s32 unknown_7B0;                    /* 0x7B0 */
    void *unknown_7B4;                  /* 0x7B4 */
    s32 sub;                            /* 0x7B8 */
    void *unknown_7BC;                  /* 0x7BC */
    s32 unknown_7C0;                    /* 0x7C0 */
    s32 unknown_7C4;                    /* 0x7C4 */
    s32 unknown_7C8;                    /* 0x7C8 */
    s32 unknown_7CC;                    /* 0x7CC */
    s8 unknown_7D0;                     /* 0x7D0 */
    s8 unknown_7D1;                     /* 0x7D1 */
    u8 pad7D2[0x814 - 0x7D2];
    s32 unknown_814;                    /* 0x814 */
    void *unknown_818;                  /* 0x818 */
    s32 unknown_81C;                    /* 0x81C */
    void *unknown_820;                  /* 0x820 */
    s32 unknown_824;                    /* 0x824 */
    s32 linked;                         /* 0x828: also active, count */
    void *slots[16];                    /* 0x82C: also links, children */
    void *count;                        /* 0x86C: also path */
    void *capacity;                     /* 0x870: also nodes, storage */
    s32 unknown_874;                    /* 0x874: also count */
    u8 pad878[0x880 - 0x878];
    SimdVector path;                    /* 0x880: also path_position */
    SimdVector unknown_890;             /* 0x890 */
    SimdVector unknown_8A0;             /* 0x8A0 */
    SimdVector unknown_8B0;             /* 0x8B0 */
    SimdVector unknown_8C0;             /* 0x8C0 */
    SimdVector path_direction;          /* 0x8D0 */
    f32 path_blend;                     /* 0x8E0 */
    f32 unknown_8E4;                    /* 0x8E4 */
    void *unknown_8E8;                  /* 0x8E8 */
    b8 path_done;                       /* 0x8EC */
    u8 pad8ED[0x8F0 - 0x8ED];
    u8 cursor[64];                      /* 0x8F0 */
    SimdVector history[6];              /* 0x930 */
    SimdVector from;                    /* 0x990 */
    SimdVector to;                      /* 0x9A0 */
    s32 index;                          /* 0x9B0 */
    f32 speed;                          /* 0x9B4 */
    f32 target;                         /* 0x9B8 */
    f32 unknown_9BC;                    /* 0x9BC: also step */
    u8 pad9C0[0x9C4 - 0x9C0];
    s32 bone;                           /* 0x9C4 */
    u8 pad9C8[0x9D0 - 0x9C8];
    SimdVector local[4];                /* 0x9D0: also local_row */
    f32 angle;                          /* 0xA10 */
    f32 rate;                           /* 0xA14 */
    void *targets;                      /* 0xA18 */
    s32 unknown_A1C;                    /* 0xA1C */
    b8 active;                          /* 0xA20 */
    b8 reset;                           /* 0xA21: also flag */
    u8 padA22[0xA24 - 0xA22];
    f32 distance;                       /* 0xA24 */
    u8 padA28[0xA30 - 0xA28];
    SimdVector axis;                    /* 0xA30 */
    SimdOctaword pose[12];              /* 0xA40: also pose_points */
    SimdVector unknown_BC0;             /* 0xBC0 */
    SimdVector unknown_BD0;             /* 0xBD0 */
    SimdVector unknown_BE0;             /* 0xBE0 */
    f32 unknown_BF0;                    /* 0xBF0 */
    u8 padBF4[0xC0C - 0xBF4];
    s16 unknown_C0C;                    /* 0xC0C */
    u8 padC0E[0xC10 - 0xC0E];
    b8 unknown_C10;                     /* 0xC10: also active */
    u8 padC11[0xC14 - 0xC11];
    s32 effect;                         /* 0xC14 */
    u8 padC18[0xC20 - 0xC18];
    u8 pieces[9120];                    /* 0xC20 */
    s32 tail;                           /* 0x2FC0 */
    s32 unknown_2FC4;                   /* 0x2FC4 */
    s32 unknown_2FC8;                   /* 0x2FC8 */
    b8 flag;                            /* 0x2FCC */
} SkyGenerator;

#endif
