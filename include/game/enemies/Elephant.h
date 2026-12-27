#ifndef GAME_ENEMIES_ELEPHANT_H
#define GAME_ENEMIES_ELEPHANT_H

#include "game/types.h"

struct Body;
struct ChildMethods;
struct Handler;
struct Param;
struct Params;

/* Table of virtual functions: Elephant_vtable. */
typedef struct Elephant {
    const void *vtable;                 /* 0x00 */
    void *count;                        /* 0x04: also owner */
    s32 values8[1];                     /* 0x08 */
    void *portC;                        /* 0x0C: also portC_vtable */
    void *portC_owner;                  /* 0x10 */
    void *port14;                       /* 0x14: also port14_vtable */
    void *port14_owner;                 /* 0x18 */
    struct Params *params;              /* 0x1C */
    struct Param *param;                /* 0x20 */
    s32 unknown_24;                     /* 0x24 */
    struct Body *body;                  /* 0x28: also model */
    s32 index;                          /* 0x2C */
    SimdVector transform[4];            /* 0x30: also matrix, transform_row */
    void *table;                        /* 0x70: also first */
    void *second;                       /* 0x74 */
    u8 pad78[0x80 - 0x78];
    u8 unknown_80[656];                 /* 0x80: also table */
    SimdVector position;                /* 0x310 */
    SimdVector direction;               /* 0x320 */
    f32 scale;                          /* 0x330 */
    u8 pad334[0x340 - 0x334];
    SimdVector rotation;                /* 0x340 */
    s64 id;                             /* 0x350 */
    u8 pad358[0x370 - 0x358];
    s32 active;                         /* 0x370 */
    u8 pad374[0x3D0 - 0x374];
    struct ChildMethods *mover;         /* 0x3D0: also child0, child0_methods */
    void *mover_body;                   /* 0x3D4 */
    u8 pad3D8[0x400 - 0x3D8];
    struct Handler *handler400;         /* 0x400 */
    struct Handler *handler404;         /* 0x404 */
    u8 pad408[0x42C - 0x408];
    s32 mover_mode;                     /* 0x42C */
    f32 mover_unk60;                    /* 0x430 */
    f32 mover_unk64;                    /* 0x434 */
    b8 mover_b68;                       /* 0x438 */
    b8 mover_b69;                       /* 0x439 */
    u8 pad43A[0x43B - 0x43A];
    b8 mover_b6B;                       /* 0x43B */
    f32 mover_unk6C;                    /* 0x43C */
    void *port440;                      /* 0x440: also port440_vtable */
    void *port440_owner;                /* 0x444 */
    struct Handler *mover_handler;      /* 0x448: also moverHandler, port440_value */
    void *port44C;                      /* 0x44C: also port44C_vtable */
    void *port44C_owner;                /* 0x450 */
    struct Handler *mover_steps;        /* 0x454: also moverSteps, link454, t454 */
    void *part454_state;                /* 0x458: also link454_id */
    struct Handler *link454_handler;    /* 0x45C */
    struct ChildMethods *child1;        /* 0x460: also child1_methods */
    u8 pad464[0x490 - 0x464];
    struct Handler *handler490;         /* 0x490 */
    struct Handler *handler494;         /* 0x494 */
    u8 pad498[0x4D0 - 0x498];
    void *port4D0;                      /* 0x4D0: also port4D0_vtable */
    void *port4D0_owner;                /* 0x4D4 */
    s32 port4D0_value;                  /* 0x4D8 */
    void *port4DC;                      /* 0x4DC: also port4DC_vtable */
    void *port4DC_owner;                /* 0x4E0 */
    struct Handler *link4E4;            /* 0x4E4: also part4E4, link4E4_target, part4E4_handler */
    void *part4E4_state;                /* 0x4E8: also link4E4_id */
    struct Handler *link4E4_handler;    /* 0x4EC */
    struct ChildMethods *state;         /* 0x4F0: also child2, child2_methods */
    u8 pad4F4[0x504 - 0x4F4];
    struct Handler *handler504;         /* 0x504 */
    struct Handler *handler508;         /* 0x508 */
    struct Handler *state_table;        /* 0x50C: also state */
    void *state_item;                   /* 0x510 */
    s32 state_timer;                    /* 0x514 */
    b8 state_flag;                      /* 0x518 */
    b8 enabled519;                      /* 0x519 */
    b8 state_active;                    /* 0x51A */
    u8 pad51B[0x51C - 0x51B];
    void *port51C;                      /* 0x51C: also port51C_vtable */
    void *port51C_owner;                /* 0x520 */
    struct Handler *handler;            /* 0x524: also state_handler, port51C_value */
    void *port528;                      /* 0x528: also port528_vtable */
    void *port528_owner;                /* 0x52C */
    struct Handler *steps;              /* 0x530: also link530, t530, part530 */
    void *part530_state;                /* 0x534: also link530_id */
    struct Handler *link530_handler;    /* 0x538 */
    struct ChildMethods *child3;        /* 0x53C: also child3_methods */
    u8 pad540[0x544 - 0x540];
    struct Handler *handler544;         /* 0x544 */
    u8 pad548[0x554 - 0x548];
    void *port554;                      /* 0x554: also port554_vtable */
    void *port554_owner;                /* 0x558 */
    s32 port554_value;                  /* 0x55C */
    struct Handler *link560;            /* 0x560: also part560, link560_target, part560_handler */
    void *part560_state;                /* 0x564: also link560_id */
    struct Handler *link560_handler;    /* 0x568 */
    void *child4;                       /* 0x56C: also child4_vtable */
    void *child4_owner;                 /* 0x570 */
    u8 pad574[0x59C - 0x574];
    s16 slot59C;                        /* 0x59C */
    s16 slot59E;                        /* 0x59E */
    u8 part5A0[4];                      /* 0x5A0 */
    void *link5A4;                      /* 0x5A4: also next, t5A4, link5A4_target */
    void *link5A4_id;                   /* 0x5A8 */
    struct Handler *link5A4_handler;    /* 0x5AC */
    void *child5;                       /* 0x5B0: also child5_vtable */
    void *child5_owner;                 /* 0x5B4 */
    b8 flag5B8;                         /* 0x5B8 */
    u8 pad5B9[0x5C0 - 0x5B9];
    u8 body5C0[80];                     /* 0x5C0 */
    void *link610;                      /* 0x610: also link610_target */
    void *link610_id;                   /* 0x614 */
    struct Handler *link610_handler;    /* 0x618 */
    struct ChildMethods *child6;        /* 0x61C: also child6_methods */
    struct Handler *handler620;         /* 0x620 */
    f32 unknown_624;                    /* 0x624 */
    f32 unknown_628;                    /* 0x628 */
    s32 unknown_62C;                    /* 0x62C */
    void *port630;                      /* 0x630: also port630_vtable */
    void *port630_owner;                /* 0x634 */
    void *port630_value;                /* 0x638 */
    void *link63C;                      /* 0x63C: also link63C_target */
    void *link63C_id;                   /* 0x640 */
    struct Handler *link63C_handler;    /* 0x644 */
    void *base648;                      /* 0x648: also base648_vtable */
    void *source64C;                    /* 0x64C */
    struct Handler *link650;            /* 0x650: also part650, link650_target, part650_handler */
    void *actor;                        /* 0x654: also link650_id, part650_state */
    struct Handler *link650_handler;    /* 0x658 */
    void *port65C;                      /* 0x65C: also port65C_vtable */
    void *port65C_owner;                /* 0x660 */
    s32 unknown_664;                    /* 0x664 */
    f32 unknown_668;                    /* 0x668 */
    f32 unknown_66C;                    /* 0x66C */
    void *target;                       /* 0x670 */
    u8 pad674[0x678 - 0x674];
    s32 unknown_678;                    /* 0x678 */
    s32 unknown_67C;                    /* 0x67C */
    SimdVector body680;                 /* 0x680: also probe, probe_start */
    SimdVector probe_end;               /* 0x690 */
    void *storage;                      /* 0x6A0 */
    s32 space;                          /* 0x6A4 */
    s32 buttons;                        /* 0x6A8: also probe_flags */
    struct Handler *handler6AC;         /* 0x6AC */
    void *unknown_6B0;                  /* 0x6B0 */
    b8 flag6B4;                         /* 0x6B4 */
    b8 flag6B5;                         /* 0x6B5 */
    u8 pad6B6[0x6C0 - 0x6B6];
    void *port6C0;                      /* 0x6C0: also port6C0_vtable */
    void *port6C0_owner;                /* 0x6C4 */
    u32 latched;                        /* 0x6C8: also port6C0_value */
    s32 mode;                           /* 0x6CC */
    f32 timer;                          /* 0x6D0 */
    u8 pad6D4[0x6D8 - 0x6D4];
    f32 unknown_6D8;                    /* 0x6D8: also timer */
    b8 flag6DC;                         /* 0x6DC: also active */
    b8 flag6DD;                         /* 0x6DD */
    b8 flag6DE;                         /* 0x6DE */
    u8 pad6DF[0x6E0 - 0x6DF];
    s32 unknown_6E0;                    /* 0x6E0 */
    f32 delay;                          /* 0x6E4 */
    s32 joint;                          /* 0x6E8 */
    f32 angle;                          /* 0x6EC */
    u8 matrix6F0[64];                   /* 0x6F0 */
    SimdVector matrix730[4];            /* 0x730: also body, body_row */
    u8 components[416];                 /* 0x770: also items */
    u8 pad910[0x940 - 0x910];
    s32 unknown_940;                    /* 0x940 */
    u8 pad944[0x94C - 0x944];
    s32 selected;                       /* 0x94C */
    s32 slot;                           /* 0x950 */
    u8 pad954[0x960 - 0x954];
    f32 first_input;                    /* 0x960 */
    u8 pad964[0x998 - 0x964];
    s32 unknown_998;                    /* 0x998 */
    u8 pad99C[0x9A4 - 0x99C];
    s32 selected2;                      /* 0x9A4 */
    s32 slot2;                          /* 0x9A8 */
    u8 pad9AC[0x9B8 - 0x9AC];
    f32 second_input;                   /* 0x9B8 */
    u8 pad9BC[0x9C0 - 0x9BC];
    struct ChildMethods *child7;        /* 0x9C0: also child7_methods */
    u8 pad9C4[0x9D0 - 0x9C4];
    void *attachment;                   /* 0x9D0 */
    u8 pad9D4[0xEF0 - 0x9D4];
    struct Handler *action;             /* 0xEF0: also ctrl, linkEF0, action_handler */
    void *action_state;                 /* 0xEF4: also linkEF0_id */
    struct Handler *linkEF0_handler;    /* 0xEF8 */
    u8 padEFC[0xF00 - 0xEFC];
    s32 entries;                        /* 0xF00: also slots */
    u8 padF04[0xF08 - 0xF04];
    void *left;                         /* 0xF08 */
    u8 padF0C[0xF20 - 0xF0C];
    SimdOctaword leftName;              /* 0xF20 */
    u8 padF40[0xF60 - 0xF40];
    s32 unknown_F60;                    /* 0xF60 */
    u8 padF64[0xF68 - 0xF64];
    void *right;                        /* 0xF68 */
    u8 padF6C[0xF80 - 0xF6C];
    SimdOctaword rightName;             /* 0xF80 */
    u8 padFA0[0xFC0 - 0xFA0];
    char extra[24];                     /* 0xFC0: also slots, linksFC0 */
    void *tail;                         /* 0xFD8: also pair */
    void *unknown_FDC;                  /* 0xFDC */
    b8 flagFE0;                         /* 0xFE0 */
    u8 padFE1[0xFE4 - 0xFE1];
    s32 unknown_FE4;                    /* 0xFE4 */
    u8 padFE8[0xFF0 - 0xFE8];
    u8 pieces[9600];                    /* 0xFF0: also entries */
    s32 unknown_3570;                   /* 0x3570: also tail */
    s32 unknown_3574;                   /* 0x3574 */
    s32 unknown_3578;                   /* 0x3578 */
    b8 flag357C;                        /* 0x357C */
} Elephant;

#endif
