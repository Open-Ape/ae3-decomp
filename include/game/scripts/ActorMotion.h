#ifndef GAME_SCRIPTS_ACTOR_MOTION_H
#define GAME_SCRIPTS_ACTOR_MOTION_H

#include "game/types.h"

/* 0x8 bytes. Table of virtual functions: ActorMotion_vtable. */
typedef struct ActorMotion {
    const void *vtable;                 /* 0x00 */
    void *unknown_4;                    /* 0x04 */
} ActorMotion;

#endif
