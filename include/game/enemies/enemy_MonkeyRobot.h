#ifndef GAME_ENEMIES_ENEMY_MONKEY_ROBOT_H
#define GAME_ENEMIES_ENEMY_MONKEY_ROBOT_H

#include "game/types.h"

struct Brain;
struct ChildMethods;
struct Handler;
struct Model;
struct NamePair;
struct Settings;

/* Table of virtual functions: enemy_MonkeyRobot_vtable. */
typedef struct enemy_MonkeyRobot {
    const void *vtable;                 /* 0x00 */
    void *count;                        /* 0x04: also owner */
    void *port8;                        /* 0x08: also port8_vtable */
    void *port8_owner;                  /* 0x0C */
    void *timer;                        /* 0x10: also timer_vtable */
    b8 shown;                           /* 0x14: also timer_flag4 */
    u8 pad15[0x18 - 0x15];
    s32 timer_value8;                   /* 0x18 */
    s32 timer_valueC;                   /* 0x1C */
    f32 timer_value10;                  /* 0x20 */
    b8 timer_flag14;                    /* 0x24 */
    u8 pad25[0x28 - 0x25];
    void *port28;                       /* 0x28: also port28_vtable */
    void *port28_owner;                 /* 0x2C */
    s32 values30;                       /* 0x30 */
    struct Settings *settings;          /* 0x34: also param */
    struct Model *model;                /* 0x38: also body, owner */
    u8 pad3C[0x40 - 0x3C];
    SimdVector position;                /* 0x40 */
    SimdVector previous;                /* 0x50 */
    s32 index;                          /* 0x60 */
    u8 pad64[0x70 - 0x64];
    SimdVector transform;               /* 0x70: also matrix */
    SimdVector transform_y;             /* 0x80 */
    SimdVector transform_z;             /* 0x90 */
    SimdVector transform_w;             /* 0xA0 */
    void *unknown_B0;                   /* 0xB0 */
    void *unknown_B4;                   /* 0xB4 */
    u8 padB8[0xC0 - 0xB8];
    u8 table[656];                      /* 0xC0 */
    SimdVector facing;                  /* 0x350: also position */
    SimdVector direction;               /* 0x360 */
    f32 scale;                          /* 0x370 */
    u8 pad374[0x380 - 0x374];
    SimdVector rotation;                /* 0x380 */
    s64 id;                             /* 0x390 */
    u8 pad398[0x3A0 - 0x398];
    void *unknown_3A0;                  /* 0x3A0 */
    u8 pad3A4[0x3B0 - 0x3A4];
    u8 body3B0[112];                    /* 0x3B0: also motion */
    void *port420;                      /* 0x420: also port420_vtable */
    void *port420_owner;                /* 0x424 */
    u8 pad428[0x430 - 0x428];
    struct ChildMethods *child0;        /* 0x430: also mover, child0_methods */
    u8 pad434[0x460 - 0x434];
    struct Handler *handler460;         /* 0x460 */
    struct Handler *handler464;         /* 0x464 */
    u8 pad468[0x48C - 0x468];
    s32 mover_mode;                     /* 0x48C */
    f32 mover_unk60;                    /* 0x490 */
    f32 mover_unk64;                    /* 0x494 */
    b8 mover_unk68;                     /* 0x498 */
    b8 mover_unk69;                     /* 0x499 */
    b8 mover_unk6A;                     /* 0x49A */
    b8 mover_unk6B;                     /* 0x49B */
    u8 pad49C[0x4A0 - 0x49C];
    void *port4A0;                      /* 0x4A0: also port4A0_vtable */
    void *port4A0_owner;                /* 0x4A4 */
    struct Handler *port4A0_value;      /* 0x4A8: also mover_handler */
    void *port4AC;                      /* 0x4AC: also port4AC_vtable */
    void *port4AC_owner;                /* 0x4B0 */
    struct Handler *part4B4;            /* 0x4B4: also link4B4, steps, part4B4_handler */
    void *part4B4_state;                /* 0x4B8: also link4B4_id */
    struct Handler *link4B4_handler;    /* 0x4BC */
    struct ChildMethods *child1;        /* 0x4C0: also child1_methods */
    u8 pad4C4[0x4C8 - 0x4C4];
    struct Handler *handler4C8;         /* 0x4C8 */
    u8 pad4CC[0x4E8 - 0x4CC];
    void *port4E8;                      /* 0x4E8: also port4E8_vtable */
    void *port4E8_owner;                /* 0x4EC */
    s32 port4E8_value;                  /* 0x4F0 */
    struct Handler *part4F4;            /* 0x4F4: also link4F4, part4F4_handler, link4F4_target */
    void *part4F4_state;                /* 0x4F8: also link4F4_id */
    struct Handler *link4F4_handler;    /* 0x4FC */
    struct ChildMethods *child2;        /* 0x500: also child2_methods */
    u8 pad504[0x508 - 0x504];
    struct Handler *handler508;         /* 0x508 */
    u8 pad50C[0x590 - 0x50C];
    void *port590;                      /* 0x590: also port590_vtable */
    void *port590_owner;                /* 0x594 */
    s32 port590_value;                  /* 0x598 */
    struct Handler *part59C;            /* 0x59C: also link59C, part59C_handler, link59C_target */
    void *part59C_state;                /* 0x5A0: also link59C_id */
    struct Handler *link59C_handler;    /* 0x5A4 */
    u8 pad5A8[0x5B0 - 0x5A8];
    struct ChildMethods *child3;        /* 0x5B0: also child3_methods */
    u8 pad5B4[0x5E0 - 0x5B4];
    struct Handler *handler5E0;         /* 0x5E0 */
    struct Handler *handler5E4;         /* 0x5E4 */
    u8 pad5E8[0x620 - 0x5E8];
    void *port620;                      /* 0x620: also port620_vtable */
    void *port620_owner;                /* 0x624 */
    s32 port620_value;                  /* 0x628 */
    void *port62C;                      /* 0x62C: also port62C_vtable */
    void *port62C_owner;                /* 0x630 */
    void *link634;                      /* 0x634: also link634_target */
    void *link634_id;                   /* 0x638 */
    struct Handler *link634_handler;    /* 0x63C */
    struct ChildMethods *child4;        /* 0x640: also state, child4_methods */
    u8 pad644[0x654 - 0x644];
    struct Handler *handler654;         /* 0x654 */
    struct Handler *handler658;         /* 0x658 */
    struct NamePair *state;             /* 0x65C: also state_table, state_clips */
    void *state_item;                   /* 0x660 */
    s32 state_timer;                    /* 0x664 */
    b8 state_flag;                      /* 0x668 */
    b8 enabled669;                      /* 0x669 */
    b8 state_active;                    /* 0x66A */
    u8 pad66B[0x66C - 0x66B];
    void *port66C;                      /* 0x66C: also port66C_vtable */
    void *port66C_owner;                /* 0x670 */
    struct Handler *handler;            /* 0x674: also state_handler, port66C_value */
    void *port678;                      /* 0x678: also port678_vtable */
    void *port678_owner;                /* 0x67C */
    struct Handler *steps;              /* 0x680: also part680, link680, part680_handler */
    void *part680_state;                /* 0x684: also link680_id */
    struct Handler *link680_handler;    /* 0x688 */
    struct ChildMethods *child5;        /* 0x68C: also child5_methods */
    u8 pad690[0x694 - 0x690];
    struct Handler *handler694;         /* 0x694 */
    u8 pad698[0x6A4 - 0x698];
    void *port6A4;                      /* 0x6A4: also port6A4_vtable */
    void *port6A4_owner;                /* 0x6A8 */
    s32 port6A4_value;                  /* 0x6AC */
    struct Handler *part6B0;            /* 0x6B0: also link6B0, part6B0_handler, link6B0_target */
    void *part6B0_state;                /* 0x6B4: also link6B0_id */
    struct Handler *link6B0_handler;    /* 0x6B8 */
    struct ChildMethods *child6;        /* 0x6BC: also child6_methods */
    struct Handler *handler6C0;         /* 0x6C0 */
    f32 unknown_6C4;                    /* 0x6C4 */
    f32 unknown_6C8;                    /* 0x6C8 */
    s32 unknown_6CC;                    /* 0x6CC */
    void *port6D0;                      /* 0x6D0: also port6D0_vtable */
    void *port6D0_owner;                /* 0x6D4 */
    s32 port6D0_value;                  /* 0x6D8 */
    struct Handler *part6DC;            /* 0x6DC: also link6DC, part6DC_handler, link6DC_target */
    void *part6DC_state;                /* 0x6E0: also link6DC_id */
    struct Handler *link6DC_handler;    /* 0x6E4 */
    struct ChildMethods *child7;        /* 0x6E8: also child7_methods */
    struct Handler *handler6EC;         /* 0x6EC */
    f32 unknown_6F0;                    /* 0x6F0 */
    f32 unknown_6F4;                    /* 0x6F4 */
    s32 unknown_6F8;                    /* 0x6F8 */
    void *port6FC;                      /* 0x6FC: also port6FC_vtable */
    void *port6FC_owner;                /* 0x700 */
    void *port6FC_value;                /* 0x704 */
    struct Handler *part708;            /* 0x708: also link708, part708_handler, link708_target */
    void *part708_state;                /* 0x70C: also link708_id */
    struct Handler *link708_handler;    /* 0x710 */
    void *base714;                      /* 0x714: also base714_vtable */
    void *source718;                    /* 0x718 */
    struct Handler *sensor;             /* 0x71C: also part71C, link71C, part71C_handler */
    struct Brain *part71C_state;        /* 0x720: also link71C_id, sensor_brain */
    struct Handler *link71C_handler;    /* 0x724 */
    void *port728;                      /* 0x728: also port728_vtable */
    void *port728_owner;                /* 0x72C */
    s32 unknown_730;                    /* 0x730 */
    f32 floats734[5];                   /* 0x734 */
    u8 pad748[0x74C - 0x748];
    b8 flag74C;                         /* 0x74C */
    u8 pad74D[0x750 - 0x74D];
    f32 unknown_750;                    /* 0x750 */
    f32 unknown_754;                    /* 0x754 */
    b8 flag758;                         /* 0x758 */
    b8 flag759;                         /* 0x759 */
    u8 pad75A[0x75C - 0x75A];
    s32 unknown_75C;                    /* 0x75C */
    b8 flag760;                         /* 0x760 */
    u8 pad761[0x764 - 0x761];
    void *port764;                      /* 0x764: also port764_vtable */
    void *port764_owner;                /* 0x768 */
    void *port76C;                      /* 0x76C: also port76C_vtable */
    void *port76C_owner;                /* 0x770 */
    void *port774;                      /* 0x774: also port774_vtable */
    void *port774_owner;                /* 0x778 */
    s32 unknown_77C;                    /* 0x77C */
    u8 pad780[0x790 - 0x780];
    SimdVector goal;                    /* 0x790: also pos */
    s32 unknown_7A0;                    /* 0x7A0 */
    s32 unknown_7A4;                    /* 0x7A4 */
    s32 unknown_7A8;                    /* 0x7A8 */
    s32 unknown_7AC;                    /* 0x7AC */
    u8 pad7B0[0x7B4 - 0x7B0];
    f32 delay;                          /* 0x7B4 */
    s32 unknown_7B8;                    /* 0x7B8 */
    u8 pad7BC[0x7C0 - 0x7BC];
    b8 enabled;                         /* 0x7C0: also flag7C0, linked */
    b8 active;                          /* 0x7C1: also flag7C1 */
    b8 flag7C2;                         /* 0x7C2 */
    b8 flag7C3;                         /* 0x7C3: also hidden */
    b8 behind;                          /* 0x7C4 */
    u8 unknown_7C5;                     /* 0x7C5 */
    u8 pad7C6[0x7C8 - 0x7C6];
    s32 unknown_7C8;                    /* 0x7C8 */
    f32 railSpeed;                      /* 0x7CC */
    f32 speed;                          /* 0x7D0 */
    f32 angleX;                         /* 0x7D4 */
    f32 targetX;                        /* 0x7D8 */
    f32 angleY;                         /* 0x7DC: also angle */
    f32 targetY;                        /* 0x7E0 */
    s32 joint;                          /* 0x7E4 */
    u8 pad7E8[0x7F0 - 0x7E8];
    SimdVector railPoint;               /* 0x7F0 */
    SimdVector railAxis;                /* 0x800 */
    SimdVector matrix810;               /* 0x810 */
    SimdVector unknown_820;             /* 0x820 */
    SimdVector unknown_830;             /* 0x830 */
    SimdVector unknown_840;             /* 0x840 */
    SimdVector body;                    /* 0x850: also matrix850 */
    SimdVector body_y;                  /* 0x860 */
    SimdVector body_z;                  /* 0x870 */
    SimdVector body_w;                  /* 0x880 */
    u8 pad890[0x8A4 - 0x890];
    s32 last;                           /* 0x8A4 */
    u8 pad8A8[0x8E0 - 0x8A8];
    s32 unknown_8E0;                    /* 0x8E0: also count */
    void *segments;                     /* 0x8E4: also buffer */
    void *objects;                      /* 0x8E8: also items */
    void *storage;                      /* 0x8EC */
    s32 single;                         /* 0x8F0: also target, single_words */
    u8 pad8F4[0x8F8 - 0x8F4];
    u8 pairs[16];                       /* 0x8F8: also pair */
    u8 pad908[0x9BC - 0x908];
    f32 component_value;                /* 0x9BC */
    u8 pad9C0[0xA10 - 0x9C0];
    s32 first;                          /* 0xA10 */
    u8 padA14[0xA1C - 0xA14];
    s32 selected;                       /* 0xA1C */
    s32 slot;                           /* 0xA20 */
    u8 padA24[0xA30 - 0xA24];
    f32 first_input;                    /* 0xA30 */
    u8 padA34[0xA68 - 0xA34];
    s32 second;                         /* 0xA68 */
    u8 padA6C[0xA74 - 0xA6C];
    s32 selected2;                      /* 0xA74 */
    s32 slot2;                          /* 0xA78 */
    u8 padA7C[0xA88 - 0xA7C];
    f32 second_input;                   /* 0xA88 */
    u8 padA8C[0xA90 - 0xA8C];
    u8 tag[64];                         /* 0xA90 */
    struct Handler *partAD0;            /* 0xAD0: also linkAD0, link, partAD0_handler */
    void *partAD0_state;                /* 0xAD4: also linkAD0_id */
    struct Handler *linkAD0_handler;    /* 0xAD8 */
    u8 padADC[0xAE8 - 0xADC];
    void *unknown_AE8;                  /* 0xAE8 */
    u8 padAEC[0xDE0 - 0xAEC];
    u8 motions[2816];                   /* 0xDE0: also items, group, parts */
    u8 motions18E0[352];                /* 0x18E0: also pair, extra, slotA */
    u8 body1A40[72];                    /* 0x1A40: also end, tail */
    s32 body1A88;                       /* 0x1A88: also sub */
    s32 unknown_1A8C;                   /* 0x1A8C */
    s32 unknown_1A90;                   /* 0x1A90 */
    s32 unknown_1A94;                   /* 0x1A94 */
    s8 tracking;                        /* 0x1A98 */
    u8 pad1A99[0x1AA0 - 0x1A99];
    s32 tail;                           /* 0x1AA0 */
    s32 unknown_1AA4;                   /* 0x1AA4 */
    s32 unknown_1AA8;                   /* 0x1AA8 */
    f32 unknown_1AAC;                   /* 0x1AAC */
    s32 unknown_1AB0;                   /* 0x1AB0 */
    s32 unknown_1AB4;                   /* 0x1AB4 */
    f32 unknown_1AB8;                   /* 0x1AB8 */
    u8 pad1ABC[0x1AC0 - 0x1ABC];
    SimdVector unknown_1AC0;            /* 0x1AC0 */
    SimdVector unknown_1AD0;            /* 0x1AD0 */
    SimdVector unknown_1AE0;            /* 0x1AE0 */
    SimdVector unknown_1AF0;            /* 0x1AF0 */
    u8 entries[9120];                   /* 0x1B00: also pieces */
    s32 unknown_3EA0;                   /* 0x3EA0: also tail */
    s32 unknown_3EA4;                   /* 0x3EA4 */
    s32 unknown_3EA8;                   /* 0x3EA8 */
    b8 flag3EAC;                        /* 0x3EAC */
    u8 pad3EAD[0x3EFC - 0x3EAD];
    s16 slot3EFC;                       /* 0x3EFC */
    s16 slot3EFE;                       /* 0x3EFE */
    s32 effect;                         /* 0x3F00 */
} enemy_MonkeyRobot;

#endif
