#ifndef GAME_OBJECTS_SEESAW_H
#define GAME_OBJECTS_SEESAW_H

#include "game/types.h"

struct Member;

/* 0x1A0 bytes. Table of virtual functions: Seesaw_vtable. */
typedef struct Seesaw {
    const void *vtable;                 /* 0x00 */
    u8 pad04[0x14 - 0x4];
    void *owner;                        /* 0x14 */
    u8 pad18[0x60 - 0x18];
    SimdVector target;                  /* 0x60 */
    SimdVector current;                 /* 0x70 */
    f32 timer;                          /* 0x80 */
    u8 pad84[0x90 - 0x84];
    void *target_vt;                    /* 0x90: also target */
    u8 pad94[0xA0 - 0x94];
    SimdVector sample;                  /* 0xA0: also sample_value */
    SimdVector rows;                    /* 0xB0 */
    SimdVector unknown_C0;              /* 0xC0 */
    SimdVector unknown_D0;              /* 0xD0 */
    SimdVector unknown_E0;              /* 0xE0 */
    SimdVector unknown_F0;              /* 0xF0 */
    SimdVector unknown_100;             /* 0x100 */
    SimdVector unknown_110;             /* 0x110 */
    SimdVector unknown_120;             /* 0x120 */
    SimdVector unknown_130;             /* 0x130 */
    SimdVector unknown_140;             /* 0x140 */
    SimdVector unknown_150;             /* 0x150 */
    SimdVector unknown_160;             /* 0x160 */
    SimdVector unknown_170;             /* 0x170 */
    struct Member *member;              /* 0x180: also owner, handle */
    f32 counter;                        /* 0x184: also time */
    f32 angle;                          /* 0x188 */
    f32 previous;                       /* 0x18C */
    s32 count;                          /* 0x190 */
    u8 pad194[0x1A0 - 0x194];
} Seesaw;

#endif
