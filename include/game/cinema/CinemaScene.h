#ifndef GAME_CINEMA_CINEMA_SCENE_H
#define GAME_CINEMA_CINEMA_SCENE_H

#include "game/types.h"

/* 0x18 bytes. Table of virtual functions: CinemaScene_vtable. */
typedef struct CinemaScene {
    const void *vtable;                 /* 0x00 */
    s8 unknown_4;                       /* 0x04 */
    u8 pad05[0x8 - 0x5];
    u8 list[4];                         /* 0x08 */
    u8 first[4];                        /* 0x0C */
    u8 second[4];                       /* 0x10 */
    u8 third[4];                        /* 0x14 */
} CinemaScene;

#endif
