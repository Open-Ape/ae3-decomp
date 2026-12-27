#ifndef GAME_SOUND_STREAM_TAG_HANDLER_H
#define GAME_SOUND_STREAM_TAG_HANDLER_H

#include "game/text/TagHandler.h"

/* 0x60 bytes. Table of virtual functions: StreamTagHandler_vtable, below TagHandler. */
typedef struct StreamTagHandler {
    TagHandler_FIELDS
    s32 a30;                            /* 0x30: also handle */
    u8 active;                          /* 0x34 */
    u8 pad35[0x38 - 0x35];
    s32 a38;                            /* 0x38: also percent, parameter */
    u8 pad3C[0x40 - 0x3C];
    SimdVector unknown_40;              /* 0x40: also name */
    SimdVector unknown_50;              /* 0x50 */
} StreamTagHandler;

#endif
