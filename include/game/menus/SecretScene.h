#ifndef GAME_MENUS_SECRET_SCENE_H
#define GAME_MENUS_SECRET_SCENE_H

#include "game/types.h"

struct SecretScreen;

/* 0x10 bytes. Table of virtual functions: SecretScene_vtable. */
typedef struct SecretScene {
    const void *vtable;                 /* 0x00 */
    u8 active;                          /* 0x04 */
    u8 pad05[0x8 - 0x5];
    s32 index;                          /* 0x08: also page, kind */
    struct SecretScreen *screen;        /* 0x0C: also object */
} SecretScene;

#endif
