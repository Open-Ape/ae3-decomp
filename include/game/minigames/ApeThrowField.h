#ifndef GAME_MINIGAMES_APE_THROW_FIELD_H
#define GAME_MINIGAMES_APE_THROW_FIELD_H

#include "game/types.h"

/* 0x1C bytes. Table of virtual functions: ApeThrowField_vtable. */
typedef struct ApeThrowField {
    const void *vtable;                 /* 0x00 */
    u8 pad04[0xC - 0x4];
    s32 unknown_C;                      /* 0x0C */
    s32 unknown_10;                     /* 0x10 */
    s32 unknown_14;                     /* 0x14 */
    void *target;                       /* 0x18: also obj */
} ApeThrowField;

#endif
