#ifndef GAME_TEXT_CTASK_H
#define GAME_TEXT_CTASK_H

#include "game/types.h"

/* Table of virtual functions: CTask_vtable.A derived class
 * begins with CTask_FIELDS. */
#define CTask_FIELDS \
    const void *vtable;                 /* 0x00 */ \
    u8 unknown_4;                       /* 0x04 */ \
    u8 unknown_5;                       /* 0x05 */ \
    b8 unknown_6;                       /* 0x06 */ \
    b8 unknown_7;                       /* 0x07 */ \
    void *member;                       /* 0x08: also inner, node */ \
    void *unknown_C;                    /* 0x0C */ \
    void *unknown_10;                   /* 0x10 */ \
    u8 pad14[0x18 - 0x14]; \
    s32 unknown_18;                     /* 0x18 */

typedef struct CTask {
    CTask_FIELDS
} CTask;

#endif
