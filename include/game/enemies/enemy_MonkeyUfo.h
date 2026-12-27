#ifndef GAME_ENEMIES_ENEMY_MONKEY_UFO_H
#define GAME_ENEMIES_ENEMY_MONKEY_UFO_H

#include "game/types.h"

struct ChildMethods;
struct Handler;
struct Model;
struct Weapon;

/* Table of virtual functions: enemy_MonkeyUfo_vtable. */
typedef struct enemy_MonkeyUfo {
    const void *vtable;                 /* 0x00 */
    void *parent;                       /* 0x04: also count */
    void *port8;                        /* 0x08: also port8_vtable */
    void *port8_owner;                  /* 0x0C */
    void *port10;                       /* 0x10: also port10_vtable */
    void *port10_owner;                 /* 0x14 */
    s32 values18;                       /* 0x18 */
    s32 unknown_1C;                     /* 0x1C */
    s32 unknown_20;                     /* 0x20 */
    struct Model *model;                /* 0x24: also owner, body */
    s32 index;                          /* 0x28 */
    u8 pad2C[0x30 - 0x2C];
    SimdVector transform;               /* 0x30: also matrix */
    SimdVector transform_y;             /* 0x40 */
    SimdVector transform_z;             /* 0x50 */
    SimdVector transform_pos;           /* 0x60 */
    void *clips;                        /* 0x70 */
    s32 unknown_74;                     /* 0x74 */
    u8 pad78[0x80 - 0x78];
    u8 table[656];                      /* 0x80 */
    SimdVector position;                /* 0x310: also facing */
    SimdVector direction;               /* 0x320 */
    f32 scale;                          /* 0x330 */
    u8 pad334[0x340 - 0x334];
    SimdVector rotation;                /* 0x340 */
    s64 id;                             /* 0x350 */
    u8 pad358[0x360 - 0x358];
    u8 body360[112];                    /* 0x360 */
    void *port3D0;                      /* 0x3D0: also port3D0_vtable */
    void *port3D0_owner;                /* 0x3D4 */
    u8 pad3D8[0x3E0 - 0x3D8];
    struct ChildMethods *child0;        /* 0x3E0: also mover, child0_methods */
    u8 pad3E4[0x410 - 0x3E4];
    struct Handler *handler410;         /* 0x410 */
    struct Handler *handler414;         /* 0x414 */
    u8 pad418[0x43C - 0x418];
    s32 mover_mode;                     /* 0x43C */
    f32 mover_unk60;                    /* 0x440 */
    f32 mover_unk64;                    /* 0x444 */
    b8 mover_unk68;                     /* 0x448 */
    b8 mover_unk69;                     /* 0x449 */
    b8 mover_unk6A;                     /* 0x44A */
    b8 mover_unk6B;                     /* 0x44B */
    f32 mover_unk6C;                    /* 0x44C */
    void *port450;                      /* 0x450: also port450_vtable */
    void *port450_owner;                /* 0x454 */
    s32 port450_value;                  /* 0x458: also mover_handler */
    void *port45C;                      /* 0x45C: also port45C_vtable */
    void *port45C_owner;                /* 0x460 */
    void *link464;                      /* 0x464: also link464_target, mover_steps */
    void *link464_id;                   /* 0x468 */
    struct Handler *link464_handler;    /* 0x46C */
    struct ChildMethods *child1;        /* 0x470: also child1_methods */
    u8 pad474[0x478 - 0x474];
    struct Handler *handler478;         /* 0x478 */
    u8 pad47C[0x498 - 0x47C];
    void *port498;                      /* 0x498: also port498_vtable */
    void *port498_owner;                /* 0x49C */
    s32 port498_value;                  /* 0x4A0 */
    void *link4A4;                      /* 0x4A4: also link4A4_target */
    void *link4A4_id;                   /* 0x4A8 */
    struct Handler *link4A4_handler;    /* 0x4AC */
    struct ChildMethods *child2;        /* 0x4B0: also child2_methods */
    u8 pad4B4[0x4B8 - 0x4B4];
    struct Handler *handler4B8;         /* 0x4B8 */
    u8 pad4BC[0x540 - 0x4BC];
    void *port540;                      /* 0x540: also port540_vtable */
    void *port540_owner;                /* 0x544 */
    s32 port540_value;                  /* 0x548 */
    void *link54C;                      /* 0x54C: also link54C_target */
    void *link54C_id;                   /* 0x550 */
    struct Handler *link54C_handler;    /* 0x554 */
    u8 pad558[0x560 - 0x558];
    struct ChildMethods *child3;        /* 0x560: also turn, child3_methods */
    s32 unknown_564;                    /* 0x564 */
    struct Handler *handler568;         /* 0x568 */
    f32 unknown_56C;                    /* 0x56C */
    SimdVector unknown_570;             /* 0x570 */
    SimdVector unknown_580;             /* 0x580 */
    s32 unknown_590;                    /* 0x590 */
    s32 unknown_594;                    /* 0x594 */
    u8 pad598[0x5A0 - 0x598];
    void *port5A0;                      /* 0x5A0: also port5A0_vtable */
    void *port5A0_owner;                /* 0x5A4 */
    struct Handler *handler5A8;         /* 0x5A8: also handler, port5A0_value */
    void *turnSteps;                    /* 0x5AC: also link5AC, steps5AC, link5AC_target */
    void *link5AC_id;                   /* 0x5B0 */
    struct Handler *link5AC_handler;    /* 0x5B4 */
    struct ChildMethods *child4;        /* 0x5B8: also state, child4_methods */
    u8 pad5BC[0x5CC - 0x5BC];
    struct Handler *handler5CC;         /* 0x5CC */
    struct Handler *handler5D0;         /* 0x5D0 */
    void *state;                        /* 0x5D4: also state_table */
    void *state_item;                   /* 0x5D8 */
    s32 state_timer;                    /* 0x5DC */
    b8 state_flag;                      /* 0x5E0 */
    b8 enabled5E1;                      /* 0x5E1 */
    b8 state_active;                    /* 0x5E2 */
    u8 pad5E3[0x5E4 - 0x5E3];
    void *port5E4;                      /* 0x5E4: also port5E4_vtable */
    void *port5E4_owner;                /* 0x5E8 */
    struct Handler *handler5EC;         /* 0x5EC: also count, state_handler, port5E4_value */
    void *port5F0;                      /* 0x5F0: also port5F0_vtable */
    void *port5F0_owner;                /* 0x5F4 */
    void *steps;                        /* 0x5F8: also link5F8, steps5F8, link5F8_target */
    void *link5F8_id;                   /* 0x5FC */
    struct Handler *link5F8_handler;    /* 0x600 */
    struct ChildMethods *child5;        /* 0x604: also child5_methods */
    u8 pad608[0x60C - 0x608];
    struct Handler *handler60C;         /* 0x60C */
    u8 pad610[0x61C - 0x610];
    void *port61C;                      /* 0x61C: also port61C_vtable */
    void *port61C_owner;                /* 0x620 */
    s32 port61C_value;                  /* 0x624 */
    void *link628;                      /* 0x628: also link628_target */
    void *link628_id;                   /* 0x62C */
    struct Handler *link628_handler;    /* 0x630 */
    struct ChildMethods *child6;        /* 0x634: also child6_methods */
    struct Handler *handler638;         /* 0x638 */
    f32 unknown_63C;                    /* 0x63C */
    f32 unknown_640;                    /* 0x640 */
    s32 unknown_644;                    /* 0x644 */
    void *port648;                      /* 0x648: also port648_vtable */
    void *port648_owner;                /* 0x64C */
    struct Handler *handler650;         /* 0x650: also port648_value */
    void *steps654;                     /* 0x654: also link654, link654_target */
    void *link654_id;                   /* 0x658 */
    struct Handler *link654_handler;    /* 0x65C */
    void *base660;                      /* 0x660: also base660_vtable */
    void *source664;                    /* 0x664 */
    void *link668;                      /* 0x668: also link668_target */
    struct Weapon *weapon;              /* 0x66C: also link668_id */
    struct Handler *link668_handler;    /* 0x670 */
    void *port674;                      /* 0x674: also port674_vtable */
    void *port674_owner;                /* 0x678 */
    f32 floats67C[5];                   /* 0x67C */
    u8 pad690[0x694 - 0x690];
    b8 flag694;                         /* 0x694 */
    u8 pad695[0x698 - 0x695];
    f32 unknown_698;                    /* 0x698 */
    f32 unknown_69C;                    /* 0x69C */
    b8 flag6A0;                         /* 0x6A0 */
    b8 flag6A1;                         /* 0x6A1 */
    u8 pad6A2[0x6A4 - 0x6A2];
    s32 unknown_6A4;                    /* 0x6A4 */
    b8 flag6A8;                         /* 0x6A8 */
    u8 pad6A9[0x6AC - 0x6A9];
    void *port6AC;                      /* 0x6AC: also port6AC_vtable */
    void *port6AC_owner;                /* 0x6B0 */
    void *port6B4;                      /* 0x6B4: also port6B4_vtable */
    void *port6B4_owner;                /* 0x6B8 */
    void *target;                       /* 0x6BC */
    u8 pad6C0[0x6D0 - 0x6C0];
    SimdVector unknown_6D0;             /* 0x6D0: also target */
    void *unknown_6E0;                  /* 0x6E0 */
    s32 unknown_6E4;                    /* 0x6E4 */
    f32 height;                         /* 0x6E8 */
    s32 unknown_6EC;                    /* 0x6EC */
    s32 unknown_6F0;                    /* 0x6F0 */
    u8 pad6F4[0x700 - 0x6F4];
    b8 flag700;                         /* 0x700 */
    b8 attached;                        /* 0x701: also flag701 */
    b8 flag702;                         /* 0x702 */
    s8 unknown_703;                     /* 0x703 */
    u8 pad704[0x7BC - 0x704];
    f32 unknown_7BC;                    /* 0x7BC */
    u8 pad7C0[0x810 - 0x7C0];
    s32 first;                          /* 0x810 */
    u8 pad814[0x81C - 0x814];
    s32 firstIndex;                     /* 0x81C */
    s32 firstSlot;                      /* 0x820 */
    u8 pad824[0x830 - 0x824];
    f32 unknown_830;                    /* 0x830 */
    u8 pad834[0x868 - 0x834];
    s32 second;                         /* 0x868 */
    u8 pad86C[0x874 - 0x86C];
    s32 secondIndex;                    /* 0x874 */
    s32 secondSlot;                     /* 0x878 */
    u8 pad87C[0x8B0 - 0x87C];
    void *link8B0;                      /* 0x8B0: also link, link8B0_target, link_child */
    void *link8B0_id;                   /* 0x8B4 */
    struct Handler *link8B0_handler;    /* 0x8B8 */
    u8 body8BC[4];                      /* 0x8BC */
    u8 pad8C0[0x8C8 - 0x8C0];
    struct Model *attachment;           /* 0x8C8 */
    u8 pad8CC[0xB70 - 0x8CC];
    SimdOctaword name;                  /* 0xB70 */
    u8 padB90[0xBC0 - 0xB90];
    u8 bodyBC0[16];                     /* 0xBC0: also motion, trail */
    SimdVector trail_position;          /* 0xBD0: also position */
    s32 unknown_BE0;                    /* 0xBE0 */
    s32 unknown_BE4;                    /* 0xBE4 */
    b8 trail_active;                    /* 0xBE8 */
    u8 padBE9[0xBEC - 0xBE9];
    s32 unknown_BEC;                    /* 0xBEC */
    u8 entries[3360];                   /* 0xBF0: also pieces */
    s32 base;                           /* 0x1910 */
    s32 unknown_1914;                   /* 0x1914 */
    s32 unknown_1918;                   /* 0x1918 */
    b8 flag191C;                        /* 0x191C */
    u8 pad191D[0x193C - 0x191D];
    s16 slots[8];                       /* 0x193C */
    s32 sound;                          /* 0x194C: also loopC */
    u8 pad1950[0x1980 - 0x1950];
    void *base1980;                     /* 0x1980: also base1980_vtable */
    s32 unknown_1984;                   /* 0x1984 */
    u8 pad1988[0x198C - 0x1988];
    s32 unknown_198C;                   /* 0x198C */
    void *base1990;                     /* 0x1990: also base1990_vtable */
    s32 unknown_1994;                   /* 0x1994 */
    u8 pad1998[0x199C - 0x1998];
    u8 flag199C;                        /* 0x199C */
} enemy_MonkeyUfo;

#endif
