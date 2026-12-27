#ifndef GAME_OBJECTS_LASERSTATE_H
#define GAME_OBJECTS_LASERSTATE_H

#include "game/types.h"

/* 0x60 bytes. Table of virtual functions: LaserState_vtable. */
typedef struct LaserState {
    const void *vtable;                 /* 0x00 */
    u8 pad04[0x14 - 0x4];
    void *actor;                        /* 0x14: also member */
    u8 pad18[0x44 - 0x18];
    s32 unknown_44;                     /* 0x44 */
    b8 unknown_48;                      /* 0x48 */
    u8 pad49[0x4C - 0x49];
    f32 unknown_4C;                     /* 0x4C */
    f32 clock;                          /* 0x50 */
    s32 unknown_54;                     /* 0x54 */
    s32 frame;                          /* 0x58 */
    s32 count;                          /* 0x5C */
} LaserState;

#endif
