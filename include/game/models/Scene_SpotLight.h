#ifndef GAME_MODELS_SCENE_SPOTLIGHT_H
#define GAME_MODELS_SCENE_SPOTLIGHT_H

#include "game/types.h"

/* Table of virtual functions: Scene_SpotLight_vtable. */
typedef struct Scene_SpotLight {
    const void *vtable;                 /* 0x00 */
    u8 pad04[0x10 - 0x4];
    SimdVector unknown_10;              /* 0x10 */
    SimdVector unknown_20;              /* 0x20 */
    SimdVector unknown_30;              /* 0x30 */
    u8 unknown_40;                      /* 0x40 */
    u8 pad41[0x44 - 0x41];
    s32 unknown_44;                     /* 0x44 */
    u8 pad48[0x50 - 0x48];
    SimdVector unknown_50;              /* 0x50 */
    SimdVector unknown_60;              /* 0x60 */
    f32 unknown_70;                     /* 0x70 */
    f32 unknown_74;                     /* 0x74 */
} Scene_SpotLight;

#endif
