#ifndef GAME_OBJECTS_ENTITYSTATE_006B63D0_H
#define GAME_OBJECTS_ENTITYSTATE_006B63D0_H

#include "game/types.h"

struct Member;

/* 0x50 bytes. Table of virtual functions: State_majin_jar_vtable. */
typedef struct State_majin_jar {
    const void *vtable;                 /* 0x00 */
    u8 pad04[0x10 - 0x4];
    SimdVector unknown_10;              /* 0x10 */
    u8 pad20[0x40 - 0x20];
    struct Member *member;              /* 0x40 */
    u8 pad44[0x50 - 0x44];
} State_majin_jar;

#endif
