#ifndef GAME_SOUND_SOUND_TESTER_H
#define GAME_SOUND_SOUND_TESTER_H

#include "game/text/CTask.h"

/* 0x28 bytes. Table of virtual functions: SoundTester_vtable, below CTask. */
typedef struct SoundTester {
    CTask_FIELDS
    u8 pad1C[0x20 - 0x1C];
    s32 unknown_20;                     /* 0x20 */
    s32 unknown_24;                     /* 0x24 */
} SoundTester;

#endif
