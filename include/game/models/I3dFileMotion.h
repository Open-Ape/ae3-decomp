#ifndef GAME_MODELS_I3D_FILE_MOTION_H
#define GAME_MODELS_I3D_FILE_MOTION_H

#include "game/types.h"

/* 0xC bytes. Table of virtual functions: I3dFileMotion_vtable. */
typedef struct I3dFileMotion {
    const void *vtable;                 /* 0x00 */
    s32 unknown_4;                      /* 0x04 */
    s32 unknown_8;                      /* 0x08 */
} I3dFileMotion;

#endif
