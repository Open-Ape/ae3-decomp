#ifndef GAME_MOVIES_SCOPE_CAMERA_H
#define GAME_MOVIES_SCOPE_CAMERA_H

#include "game/movies/PlayerCameraBase.h"

/* 0x460 bytes. Table of virtual functions: ScopeCamera_vtable, below PlayerCameraBase. */
typedef struct ScopeCamera {
    PlayerCameraBase_FIELDS
    u8 pad422[0x424 - 0x422];
    s32 unknown_424;                    /* 0x424 */
    struct ScopeCamera *unknown_428;     /* 0x428 */
    f32 lift;                           /* 0x42C */
    s8 released;                        /* 0x430: also limited */
    u8 pad431[0x434 - 0x431];
    s32 unknown_434;                    /* 0x434 */
    f32 blend;                          /* 0x438: also blend_time */
    s32 blend_duration;                 /* 0x43C */
    s32 blend_curve;                    /* 0x440 */
    f32 blend_value;                    /* 0x444 */
    s32 blend_from;                     /* 0x448 */
    s32 blend_to;                       /* 0x44C */
    SimdVector previousEye;             /* 0x450 */
} ScopeCamera;

#endif
