#ifndef GAME_SCRIPTS_SCREEN_LAUNCHER_EVENT_H
#define GAME_SCRIPTS_SCREEN_LAUNCHER_EVENT_H

#include "game/types.h"

/* Table of virtual functions: ScreenLauncherEvent_vtable. */
typedef struct ScreenLauncherEvent {
    const void *vtable;                 /* 0x00 */
    void *unknown_4;                    /* 0x04 */
    void *unknown_8;                    /* 0x08 */
    b8 unknown_C;                       /* 0x0C */
    b8 unknown_D;                       /* 0x0D */
    u8 unknown_E;                       /* 0x0E */
    u8 pad0F[0x10 - 0xF];
    u64 unknown_10;                     /* 0x10 */
    u8 pad18[0x20 - 0x18];
    SimdVector unknown_20;              /* 0x20 */
    SimdVector unknown_30;              /* 0x30 */
} ScreenLauncherEvent;

#endif
