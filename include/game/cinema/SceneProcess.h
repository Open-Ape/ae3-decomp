#ifndef GAME_CINEMA_SCENE_PROCESS_H
#define GAME_CINEMA_SCENE_PROCESS_H

#include "game/types.h"

/* Table of virtual functions: SceneProcess_vtable.A derived class
 * begins with SceneProcess_FIELDS. */
#define SceneProcess_FIELDS \
    const void *vtable;                 /* 0x00 */ \
    s32 unknown_4;                      /* 0x04 */ \
    s32 unknown_8;                      /* 0x08 */ \
    s32 unknown_C;                      /* 0x0C */ \
    s32 unknown_10;                     /* 0x10 */ \
    s32 unknown_14;                     /* 0x14 */ \
    s32 unknown_18;                     /* 0x18 */

typedef struct SceneProcess {
    SceneProcess_FIELDS
} SceneProcess;

#endif
