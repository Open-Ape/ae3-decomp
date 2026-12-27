#ifndef GAME_ENEMIES_GROUND_GENERATOR_H
#define GAME_ENEMIES_GROUND_GENERATOR_H

#include "game/types.h"

struct Ctrl;
struct Frame;

/* Table of virtual functions: GroundGenerator_vtable. */
typedef struct GroundGenerator {
    const void *vtable;                 /* 0x00 */
    s32 unknown_4;                      /* 0x04 */
    u8 pad08[0xC - 0x8];
    s32 unknown_C;                      /* 0x0C */
    s32 unknown_10;                     /* 0x10 */
    struct Frame *resource;             /* 0x14: also frame, owner */
    s32 skip;                           /* 0x18 */
    u8 pad1C[0x60 - 0x1C];
    void *first;                        /* 0x60: also list */
    void *second;                       /* 0x64 */
    u8 pad68[0x300 - 0x68];
    SimdVector unknown_300;             /* 0x300 */
    SimdVector unknown_310;             /* 0x310 */
    f32 unknown_320;                    /* 0x320 */
    u8 pad324[0x330 - 0x324];
    SimdVector unknown_330;             /* 0x330 */
    s64 unknown_340;                    /* 0x340 */
    u8 pad348[0x3C0 - 0x348];
    void *unknown_3C0;                  /* 0x3C0 */
    u8 pad3C4[0x3F0 - 0x3C4];
    s32 unknown_3F0;                    /* 0x3F0 */
    s32 unknown_3F4;                    /* 0x3F4 */
    u8 pad3F8[0x430 - 0x3F8];
    s32 unknown_430;                    /* 0x430 */
    void *unknown_434;                  /* 0x434 */
    s32 unknown_438;                    /* 0x438 */
    s32 unknown_43C;                    /* 0x43C */
    void *unknown_440;                  /* 0x440 */
    void *unknown_444;                  /* 0x444 */
    s32 unknown_448;                    /* 0x448 */
    s32 unknown_44C;                    /* 0x44C */
    void *unknown_450;                  /* 0x450 */
    u8 pad454[0x464 - 0x454];
    s32 unknown_464;                    /* 0x464 */
    s32 unknown_468;                    /* 0x468 */
    u8 pad46C[0x470 - 0x46C];
    s32 q_h20;                          /* 0x470 */
    s32 q_h24;                          /* 0x474 */
    b8 unknown_478;                     /* 0x478 */
    u8 unknown_479;                     /* 0x479 */
    u8 q_b2A;                           /* 0x47A */
    u8 pad47B[0x47C - 0x47B];
    s32 unknown_47C;                    /* 0x47C */
    void *unknown_480;                  /* 0x480 */
    s32 unknown_484;                    /* 0x484 */
    s32 unknown_488;                    /* 0x488 */
    void *unknown_48C;                  /* 0x48C */
    struct Ctrl *ctrl;                  /* 0x490: also a490 */
    s32 unknown_494;                    /* 0x494 */
    s32 unknown_498;                    /* 0x498 */
    void *unknown_49C;                  /* 0x49C */
    u8 pad4A0[0x4A4 - 0x4A0];
    s32 unknown_4A4;                    /* 0x4A4 */
    u8 pad4A8[0x4B4 - 0x4A8];
    s32 unknown_4B4;                    /* 0x4B4 */
    void *unknown_4B8;                  /* 0x4B8 */
    s32 unknown_4BC;                    /* 0x4BC */
    void *unknown_4C0;                  /* 0x4C0 */
    s32 unknown_4C4;                    /* 0x4C4 */
    s32 unknown_4C8;                    /* 0x4C8 */
    void *unknown_4CC;                  /* 0x4CC */
    s32 unknown_4D0;                    /* 0x4D0 */
    f32 unknown_4D4;                    /* 0x4D4 */
    f32 unknown_4D8;                    /* 0x4D8 */
    s32 unknown_4DC;                    /* 0x4DC */
    s32 unknown_4E0;                    /* 0x4E0 */
    void *unknown_4E4;                  /* 0x4E4 */
    s32 unknown_4E8;                    /* 0x4E8 */
    void *unknown_4EC;                  /* 0x4EC */
    s32 unknown_4F0;                    /* 0x4F0 */
    s32 unknown_4F4;                    /* 0x4F4 */
    s32 unknown_4F8;                    /* 0x4F8 */
    void *unknown_4FC;                  /* 0x4FC */
    s32 model;                          /* 0x500 */
    u8 pad504[0x508 - 0x504];
    f32 timer;                          /* 0x508 */
    u8 pad50C[0x7B0 - 0x50C];
    s32 unknown_7B0;                    /* 0x7B0 */
    u8 pad7B4[0x7BC - 0x7B4];
    s32 unknown_7BC;                    /* 0x7BC */
    s32 unknown_7C0;                    /* 0x7C0 */
    u8 pad7C4[0x808 - 0x7C4];
    s32 unknown_808;                    /* 0x808 */
    u8 pad80C[0x814 - 0x80C];
    s32 unknown_814;                    /* 0x814 */
    s32 unknown_818;                    /* 0x818 */
    u8 pad81C[0x830 - 0x81C];
    f32 state;                          /* 0x830 */
    f32 unknown_834;                    /* 0x834 */
    f32 unknown_838;                    /* 0x838 */
    f32 unknown_83C;                    /* 0x83C */
    b8 unknown_840;                     /* 0x840 */
    u8 pad841[0x844 - 0x841];
    s32 unknown_844;                    /* 0x844 */
    s32 unknown_848;                    /* 0x848 */
    b8 state_a;                         /* 0x84C */
    b8 state_b;                         /* 0x84D */
    u8 pad84E[0x850 - 0x84E];
    void *unknown_850;                  /* 0x850 */
    b8 unknown_854;                     /* 0x854 */
    u8 pad855[0x858 - 0x855];
    s32 unknown_858;                    /* 0x858 */
    void *unknown_85C;                  /* 0x85C */
    void *source;                       /* 0x860 */
    void *unknown_864;                  /* 0x864 */
    s32 unknown_868;                    /* 0x868 */
    s32 unknown_86C;                    /* 0x86C */
    s32 unknown_870;                    /* 0x870 */
    s32 unknown_874;                    /* 0x874 */
    b8 unknown_878;                     /* 0x878 */
    b8 unknown_879;                     /* 0x879 */
    u8 pad87A[0x8BC - 0x87A];
    s32 unknown_8BC;                    /* 0x8BC */
    void *unknown_8C0;                  /* 0x8C0 */
    s32 unknown_8C4;                    /* 0x8C4 */
    void *unknown_8C8;                  /* 0x8C8 */
    s32 unknown_8CC;                    /* 0x8CC */
    s32 active;                         /* 0x8D0 */
    void *children[16];                 /* 0x8D4: also slots */
} GroundGenerator;

#endif
