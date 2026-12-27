#ifndef GAME_ENEMIES_POWER_LOADER_H
#define GAME_ENEMIES_POWER_LOADER_H

#include "game/types.h"

struct Anim;
struct Body;
struct ChildMethods;
struct Handler;
struct Motion;
struct Param;

/* Table of virtual functions: PowerLoader_vtable. */
typedef struct PowerLoader {
    const void *vtable;                 /* 0x00 */
    s32 count;                          /* 0x04 */
    void *port8;                        /* 0x08: also port8_vtable */
    void *port8_owner;                  /* 0x0C */
    s32 unknown_10;                     /* 0x10 */
    s32 values14;                       /* 0x14 */
    s32 unknown_18;                     /* 0x18 */
    struct Param *param;                /* 0x1C: also params */
    struct Body *body;                  /* 0x20: also model, frame */
    s32 unknown_24;                     /* 0x24 */
    u8 pad28[0x30 - 0x28];
    u8 matrix[64];                      /* 0x30 */
    s32 unknown_70;                     /* 0x70 */
    s32 unknown_74;                     /* 0x74 */
    struct Anim *table;                 /* 0x78: also anim */
    s32 unknown_7C;                     /* 0x7C */
    u8 unknown_80[656];                 /* 0x80: also table */
    SimdVector position;                /* 0x310 */
    SimdVector direction;               /* 0x320 */
    f32 scale;                          /* 0x330 */
    u8 pad334[0x340 - 0x334];
    SimdVector rotation;                /* 0x340 */
    s64 id;                             /* 0x350 */
    u8 pad358[0x3BC - 0x358];
    u8 flag;                            /* 0x3BC */
    u8 pad3BD[0x3D0 - 0x3BD];
    void *port3D0;                      /* 0x3D0: also port3D0_vtable */
    void *port3D0_owner;                /* 0x3D4 */
    u8 pad3D8[0x3E0 - 0x3D8];
    struct ChildMethods *mover;         /* 0x3E0: also child0, child0_methods */
    struct Body *mover_body;            /* 0x3E4: also body */
    u8 pad3E8[0x410 - 0x3E8];
    struct Handler *handler410;         /* 0x410 */
    struct Handler *handler414;         /* 0x414 */
    u8 pad418[0x424 - 0x418];
    f32 mover_unk44;                    /* 0x424: also value */
    u8 pad428[0x43C - 0x428];
    s32 mover_mode;                     /* 0x43C: also mode */
    f32 mover_unk60;                    /* 0x440 */
    f32 mover_speed;                    /* 0x444: also speed */
    b8 mover_flag;                      /* 0x448: also flag */
    b8 mover_enabled;                   /* 0x449: also enabled */
    u8 pad44A[0x450 - 0x44A];
    void *port450;                      /* 0x450: also port450_vtable */
    void *port450_owner;                /* 0x454 */
    struct Handler *mover_handler;      /* 0x458: also handler, first, port450_value */
    void *port45C;                      /* 0x45C: also port45C_vtable */
    void *port45C_owner;                /* 0x460 */
    struct Handler *mover_steps;        /* 0x464: also steps2, part464, link464 */
    void *part464_state;                /* 0x468: also link464_id */
    struct Handler *link464_handler;    /* 0x46C */
    struct ChildMethods *child1;        /* 0x470: also child1_methods */
    u8 pad474[0x4A0 - 0x474];
    struct Handler *handler4A0;         /* 0x4A0 */
    struct Handler *handler4A4;         /* 0x4A4 */
    u8 pad4A8[0x4CC - 0x4A8];
    s32 unknown_4CC;                    /* 0x4CC */
    f32 unknown_4D0;                    /* 0x4D0 */
    f32 unknown_4D4;                    /* 0x4D4 */
    u8 unknown_4D8;                     /* 0x4D8 */
    u8 unknown_4D9;                     /* 0x4D9 */
    u8 pad4DA[0x4DC - 0x4DA];
    f32 unknown_4DC;                    /* 0x4DC */
    void *port4E0;                      /* 0x4E0: also port4E0_vtable */
    void *port4E0_owner;                /* 0x4E4 */
    s32 port4E0_value;                  /* 0x4E8 */
    void *port4EC;                      /* 0x4EC: also port4EC_vtable */
    void *port4EC_owner;                /* 0x4F0 */
    struct Handler *part4F4;            /* 0x4F4: also link4F4, part4F4_handler, link4F4_target */
    void *part4F4_state;                /* 0x4F8: also link4F4_id */
    struct Handler *link4F4_handler;    /* 0x4FC */
    struct ChildMethods *state;         /* 0x500: also child2, child2_methods */
    u8 pad504[0x514 - 0x504];
    struct Handler *handler514;         /* 0x514 */
    struct Handler *handler518;         /* 0x518 */
    void *state_table;                  /* 0x51C */
    void *state_item;                   /* 0x520 */
    s32 state_timer;                    /* 0x524 */
    b8 state_flag;                      /* 0x528 */
    b8 enabled529;                      /* 0x529 */
    b8 state_active;                    /* 0x52A */
    u8 pad52B[0x52C - 0x52B];
    void *port52C;                      /* 0x52C: also port52C_vtable */
    void *port52C_owner;                /* 0x530 */
    struct Handler *handler;            /* 0x534: also second, port52C_value */
    void *port538;                      /* 0x538: also port538_vtable */
    void *port538_owner;                /* 0x53C */
    struct Handler *steps;              /* 0x540: also part540, link540, part540_handler */
    void *part540_state;                /* 0x544: also link540_id */
    struct Handler *link540_handler;    /* 0x548 */
    struct ChildMethods *child3;        /* 0x54C: also child3_methods */
    u8 pad550[0x554 - 0x550];
    struct Handler *handler554;         /* 0x554 */
    u8 pad558[0x574 - 0x558];
    void *port574;                      /* 0x574: also port574_vtable */
    void *port574_owner;                /* 0x578 */
    void *port574_value;                /* 0x57C */
    struct Handler *part580;            /* 0x580: also link580, part580_handler, link580_target */
    void *part580_state;                /* 0x584: also link580_id */
    struct Handler *link580_handler;    /* 0x588 */
    struct ChildMethods *child4;        /* 0x58C: also child4_methods */
    u8 pad590[0x594 - 0x590];
    struct Handler *handler594;         /* 0x594 */
    u8 pad598[0x5A4 - 0x598];
    void *port5A4;                      /* 0x5A4: also port5A4_vtable */
    void *port5A4_owner;                /* 0x5A8 */
    s32 port5A4_value;                  /* 0x5AC */
    struct Handler *part5B0;            /* 0x5B0: also link5B0, part5B0_handler, link5B0_target */
    void *part5B0_state;                /* 0x5B4: also link5B0_id */
    struct Handler *link5B0_handler;    /* 0x5B8 */
    struct ChildMethods *child5;        /* 0x5BC: also child5_methods */
    struct Handler *handler5C0;         /* 0x5C0 */
    f32 unknown_5C4;                    /* 0x5C4 */
    f32 unknown_5C8;                    /* 0x5C8 */
    s32 unknown_5CC;                    /* 0x5CC */
    void *port5D0;                      /* 0x5D0: also port5D0_vtable */
    void *port5D0_owner;                /* 0x5D4 */
    void *port5D0_value;                /* 0x5D8 */
    struct Handler *part5DC;            /* 0x5DC: also link5DC, part5DC_handler, link5DC_target */
    void *part5DC_state;                /* 0x5E0: also link5DC_id */
    struct Handler *link5DC_handler;    /* 0x5E4 */
    struct ChildMethods *child6;        /* 0x5E8: also child6_methods */
    struct Handler *handler5EC;         /* 0x5EC */
    u8 pad5F0[0x5FC - 0x5F0];
    void *port5FC;                      /* 0x5FC: also port5FC_vtable */
    void *port5FC_owner;                /* 0x600 */
    s32 port5FC_value;                  /* 0x604 */
    void *link608;                      /* 0x608: also link608_target */
    void *link608_id;                   /* 0x60C */
    struct Handler *link608_handler;    /* 0x610 */
    void *child7;                       /* 0x614: also child7_vtable */
    void *child7_owner;                 /* 0x618 */
    u8 pad61C[0x628 - 0x61C];
    struct Handler *part628;            /* 0x628: also link628, part628_handler, link628_target */
    void *part628_state;                /* 0x62C: also link628_id */
    struct Handler *link628_handler;    /* 0x630 */
    void *child8;                       /* 0x634: also child8_vtable */
    void *child8_owner;                 /* 0x638 */
    u8 pad63C[0x648 - 0x63C];
    struct Handler *part648;            /* 0x648: also link648, part648_handler, link648_target */
    struct Motion *motion;              /* 0x64C: also part648_state, link648_id */
    struct Handler *link648_handler;    /* 0x650 */
    void *base654;                      /* 0x654: also base654_vtable */
    void *source658;                    /* 0x658 */
    struct Handler *part65C;            /* 0x65C: also link65C, part65C_handler, link65C_target */
    void *part65C_state;                /* 0x660: also link65C_id */
    struct Handler *link65C_handler;    /* 0x664 */
    void *port668;                      /* 0x668: also port668_vtable */
    void *port668_owner;                /* 0x66C */
    s32 floats670;                      /* 0x670 */
    s32 unknown_674;                    /* 0x674 */
    f32 angle;                          /* 0x678: also state */
    f32 unknown_67C;                    /* 0x67C */
    f32 unknown_680;                    /* 0x680 */
    f32 unknown_684;                    /* 0x684 */
    b8 flag688;                         /* 0x688: also flag, state */
    u8 pad689[0x68C - 0x689];
    f32 unknown_68C;                    /* 0x68C */
    f32 unknown_690;                    /* 0x690 */
    b8 flag694;                         /* 0x694: also state_a */
    b8 flag695;                         /* 0x695: also state_b */
    u8 pad696[0x698 - 0x696];
    u8 *current;                        /* 0x698 */
    b8 active;                          /* 0x69C: also flag69C */
    u8 pad69D[0x6A0 - 0x69D];
    void *port6A0;                      /* 0x6A0: also next, port6A0_vtable */
    void *port6A0_owner;                /* 0x6A4 */
    void *port6A8;                      /* 0x6A8: also next, port6A8_vtable */
    void *port6A8_owner;                /* 0x6AC */
    s32 unknown_6B0;                    /* 0x6B0 */
    u8 pad6B4[0x6C0 - 0x6B4];
    SimdVector hit;                     /* 0x6C0: also pos */
    s32 unknown_6D0;                    /* 0x6D0 */
    b8 flag6D4;                         /* 0x6D4 */
    u8 pad6D5[0x6D8 - 0x6D5];
    s32 mode;                           /* 0x6D8 */
    char *unknown_6DC;                  /* 0x6DC */
    u8 pad6E0[0x6EC - 0x6E0];
    b8 flag6EC;                         /* 0x6EC */
    u8 unknown_6ED;                     /* 0x6ED: also flag */
    u8 pad6EE[0x6F0 - 0x6EE];
    s32 unknown_6F0;                    /* 0x6F0 */
    f32 unknown_6F4;                    /* 0x6F4: also angle */
    u8 pad6F8[0x6FC - 0x6F8];
    s32 index;                          /* 0x6FC */
    b8 rotate;                          /* 0x700 */
    u8 pad701[0x710 - 0x701];
    u8 matrix710[64];                   /* 0x710 */
    u8 pad750[0x7FC - 0x750];
    f32 component_value;                /* 0x7FC */
    u8 pad800[0x850 - 0x800];
    s32 unknown_850;                    /* 0x850 */
    u8 pad854[0x85C - 0x854];
    u32 unknown_85C;                    /* 0x85C */
    s32 unknown_860;                    /* 0x860 */
    u8 pad864[0x870 - 0x864];
    f32 first_input;                    /* 0x870 */
    u8 pad874[0x8A8 - 0x874];
    s32 unknown_8A8;                    /* 0x8A8 */
    u8 pad8AC[0x8B4 - 0x8AC];
    u32 unknown_8B4;                    /* 0x8B4 */
    s32 unknown_8B8;                    /* 0x8B8 */
    u8 pad8BC[0x8C8 - 0x8BC];
    f32 second_input;                   /* 0x8C8 */
    u8 pad8CC[0x8D0 - 0x8CC];
    struct Handler *part8D0;            /* 0x8D0: also link8D0, part8D0_handler */
    void *part8D0_state;                /* 0x8D4: also link8D0_id */
    struct Handler *link8D0_handler;    /* 0x8D8 */
    u8 pad8DC[0x8E8 - 0x8DC];
    s32 unknown_8E8;                    /* 0x8E8 */
    u8 pad8EC[0xB90 - 0x8EC];
    SimdVector unknown_B90;             /* 0xB90 */
    SimdVector unknown_BA0;             /* 0xBA0 */
    u8 padBB0[0xBE0 - 0xBB0];
    u8 entries[9120];                   /* 0xBE0 */
    s32 unknown_2F80;                   /* 0x2F80 */
    s32 unknown_2F84;                   /* 0x2F84 */
    s32 unknown_2F88;                   /* 0x2F88 */
    b8 flag2F8C;                        /* 0x2F8C */
    u8 pad2F8D[0x2FDC - 0x2F8D];
    s32 handle;                         /* 0x2FDC */
    s16 effect;                         /* 0x2FE0: also slot2FE0 */
    s16 slot2FE2;                       /* 0x2FE2 */
} PowerLoader;

#endif
