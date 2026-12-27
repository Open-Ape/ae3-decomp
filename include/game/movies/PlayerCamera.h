#ifndef GAME_MOVIES_PLAYER_CAMERA_H
#define GAME_MOVIES_PLAYER_CAMERA_H

#include "game/movies/PlayerCameraBase.h"

/* 0x510 bytes. Table of virtual functions: PlayerCamera_vtable, below PlayerCameraBase. */
typedef struct PlayerCamera {
    PlayerCameraBase_FIELDS
    u8 pad422[0x424 - 0x422];
    s32 unknown_424;                    /* 0x424 */
    s32 unknown_428;                    /* 0x428 */
    struct PlayerCamera *unknown_42C;     /* 0x42C */
    f32 first;                          /* 0x430: also first_time, track */
    f32 first_duration;                 /* 0x434 */
    s32 first_curve;                    /* 0x438 */
    s32 unknown_43C;                    /* 0x43C */
    f32 first_value;                    /* 0x440 */
    s32 first_start;                    /* 0x444 */
    s32 first_end;                      /* 0x448 */
    f32 second;                         /* 0x44C: also second_time */
    f32 second_duration;                /* 0x450 */
    s32 second_curve;                   /* 0x454 */
    s32 unknown_458;                    /* 0x458 */
    f32 second_value;                   /* 0x45C */
    f32 second_start;                   /* 0x460 */
    f32 second_end;                     /* 0x464 */
    f32 turnTime;                       /* 0x468: also turnTime_time */
    f32 turnTime_duration;              /* 0x46C */
    s32 turnTime_curve;                 /* 0x470 */
    f32 turnTime_value;                 /* 0x474 */
    f32 turnTime_from;                  /* 0x478 */
    f32 turnTime_to;                    /* 0x47C */
    f32 turnBias;                       /* 0x480: also turnBias_time */
    f32 turnBias_duration;              /* 0x484 */
    s32 turnBias_curve;                 /* 0x488 */
    f32 turnBias_value;                 /* 0x48C */
    f32 turnBias_from;                  /* 0x490 */
    f32 turnBias_to;                    /* 0x494 */
    f32 side_time;                      /* 0x498: also side */
    f32 side_duration;                  /* 0x49C */
    s32 side_curve;                     /* 0x4A0 */
    f32 side_value;                     /* 0x4A4 */
    f32 side_start;                     /* 0x4A8: also side_from */
    f32 side_end;                       /* 0x4AC: also side_to */
    f32 forward_time;                   /* 0x4B0: also forward */
    f32 forward_duration;               /* 0x4B4 */
    s32 forward_curve;                  /* 0x4B8 */
    f32 forward_value;                  /* 0x4BC */
    f32 forward_start;                  /* 0x4C0: also forward_from */
    f32 forward_end;                    /* 0x4C4: also forward_to */
    u8 blocked;                         /* 0x4C8 */
    u8 pad4C9[0x4CC - 0x4C9];
    f32 lower;                          /* 0x4CC */
    f32 upper;                          /* 0x4D0 */
    s32 unknown_4D4;                    /* 0x4D4 */
    u8 unknown_4D8;                     /* 0x4D8 */
    b8 hold;                            /* 0x4D9: also anchored, settling */
    u8 pad4DA[0x4DC - 0x4DA];
    u32 state;                          /* 0x4DC */
    f32 distance;                       /* 0x4E0 */
    f32 factor;                         /* 0x4E4: also blend */
    s32 count;                          /* 0x4E8: also state */
    b8 corrected;                       /* 0x4EC: also reset */
    u8 pad4ED[0x4F0 - 0x4ED];
    f32 test;                           /* 0x4F0: also horizontal */
    f32 lift;                           /* 0x4F4 */
    u8 pad4F8[0x500 - 0x4F8];
    SimdVector normal;                  /* 0x500 */
} PlayerCamera;

#endif
